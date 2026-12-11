#include "TouchHandler.h"


namespace {

constexpr uint8_t REG_GESTURE_ID     = 0x01;
constexpr uint8_t REG_XH             = 0x03;
constexpr uint8_t REG_IRQ_CTL        = 0xFA;
constexpr uint8_t REG_NOR_SCAN_PER   = 0xFE; 

void checkLg(int rc, const char* func) {
    if (rc < 0) {
        throw std::runtime_error(
            std::string(func) + " failed: " + std::to_string(rc) + " (" + lguErrorText(rc) + ")"
        );
    }
}

} 

TouchHandler::TouchHandler(std::shared_ptr<I2CBus> i2cBus, const TouchHandlerConfig& cfg)
    : i2c_(std::move(i2cBus)), cfg_(cfg) {
    if (!i2c_ || !i2c_->isOpen()) {
        throw std::invalid_argument("TouchHandler requires a valid open I2CBus");
    }

    int hChip = lgGpiochipOpen(cfg_.gpioChip);
    checkLg(hChip, "lgGpiochipOpen");
    chipHandle_ = hChip;

    if (cfg_.tpRstPin >= 0) {
        int rc = lgGpioClaimOutput(chipHandle_, 0, cfg_.tpRstPin, 1);
        checkLg(rc, "lgGpioClaimOutput(TP_RST)");
        rstClaimed_ = true;
    }

    if (cfg_.tpIntPin >= 0) {
        int rc = lgGpioClaimInput(chipHandle_, LG_SET_PULL_UP, cfg_.tpIntPin);
        checkLg(rc, "lgGpioClaimInput(TP_INT)");
        intClaimed_ = true;
    }
}

TouchHandler::~TouchHandler() {
    stop();

    if (chipHandle_ >= 0) {
        if (rstClaimed_ && cfg_.tpRstPin >= 0) {
            lgGpioFree(chipHandle_, cfg_.tpRstPin);
        }
        if (intClaimed_ && cfg_.tpIntPin >= 0) {
            lgGpioFree(chipHandle_, cfg_.tpIntPin);
        }
        lgGpiochipClose(chipHandle_);
        chipHandle_ = -1;
    }
}

void TouchHandler::initController() {
    if (rstClaimed_ && cfg_.tpRstPin >= 0) {
        checkLg(lgGpioWrite(chipHandle_, cfg_.tpRstPin, 0), "lgGpioWrite(TP_RST=0)");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        checkLg(lgGpioWrite(chipHandle_, cfg_.tpRstPin, 1), "lgGpioWrite(TP_RST=1)");
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    uint8_t chipId = i2c_->readReg8(0xA7);
    if (chipId != 0xB5) {
        throw std::runtime_error("Unexpected CST816T chip ID: " + std::to_string(chipId));
    }
    i2c_->writeReg8(REG_NOR_SCAN_PER, 0x01);
    configurePointMode();
}

void TouchHandler::configurePointMode() {
    i2c_->writeReg8(REG_IRQ_CTL, 0x41);
}

bool TouchHandler::readPoint(int& outX, int& outY) {
    std::vector<uint8_t> data = i2c_->readBlock(REG_XH, 4);
    if (data.size() < 4) {
        return false;
    }

    int x = ((data[0] & 0x0F) << 8) | data[1];
    int y = ((data[2] & 0x0F) << 8) | data[3];

    if (x == 0 && y == 0) {
        return false;
    }

    outX = x;
    outY = y;
    return true;
}

SwipeDirection TouchHandler::classifySwipe(int dx, int dy) const noexcept {
    const int absDx = std::abs(dx);
    const int absDy = std::abs(dy);

    if (absDx < cfg_.minSwipePx && absDy < cfg_.minSwipePx) {
        return SwipeDirection::None;
    }

    if (absDx > absDy) {
        return (dx > 0) ? SwipeDirection::Right : SwipeDirection::Left;
    }
    return (dy > 0) ? SwipeDirection::Down : SwipeDirection::Up;
}

void TouchHandler::pushEvent(const TouchEvent& ev) {
    std::lock_guard<std::mutex> lock(queueMutex_);
    eventQueue_.push(ev);
}

std::optional<TouchEvent> TouchHandler::getEvent() {
    std::lock_guard<std::mutex> lock(queueMutex_);
    if (eventQueue_.empty()) {
        return std::nullopt;
    }
    TouchEvent ev = eventQueue_.front();
    eventQueue_.pop();
    return ev;
}

void TouchHandler::handleTouch() {
    if (running_.exchange(true)) {
        return; 
    }

    try {
        initController();
    } catch (...) {
        running_.store(false);
        throw;
    }

    worker_ = std::thread(&TouchHandler::workerLoop, this);
}

void TouchHandler::workerLoop() {
    using clock = std::chrono::steady_clock;

    bool touching = false;
    int startX = 0;
    int startY = 0;
    int lastX = 0;
    int lastY = 0;
    auto lastSampleTime = clock::now();

    while (running_.load()) {
        int irqLevel = 0;
        if (intClaimed_ && cfg_.tpIntPin >= 0) {
            irqLevel = lgGpioRead(chipHandle_, cfg_.tpIntPin);
        }

        const auto now = clock::now();

        if (irqLevel == 0) {
            int x = 0;
            int y = 0;
            if (readPoint(x, y)) {
                if (!touching) {
                    touching = true;
                    startX = x;
                    startY = y;
                }
                lastX = x;
                lastY = y;
                lastSampleTime = now;

                if (cfg_.emitTouchMove) {
                    TouchEvent moveEv;
                    moveEv.type = TouchEventType::TouchMove;
                    moveEv.x = x;
                    moveEv.y = y;
                    pushEvent(moveEv);
                }
            }
        } else if (touching) {
            const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                now - lastSampleTime
            ).count();

            if (elapsedMs >= cfg_.releaseTimeoutMs) {
                const int dx = lastX - startX;
                const int dy = lastY - startY;
                const SwipeDirection dir = classifySwipe(dx, dy);

                if (dir != SwipeDirection::None) {
                    TouchEvent swipeEv;
                    swipeEv.type = TouchEventType::Swipe;
                    swipeEv.x = lastX;
                    swipeEv.y = lastY;
                    swipeEv.dx = dx;
                    swipeEv.dy = dy;
                    swipeEv.swipe = dir;
                    pushEvent(swipeEv);
                }

                touching = false;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(cfg_.pollIntervalMs));
    }
}

void TouchHandler::stop() noexcept {
    running_.store(false);
    if (worker_.joinable()) {
        worker_.join();
    }
}