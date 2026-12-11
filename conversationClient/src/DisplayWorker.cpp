#include "../headers/DisplayWorker.h"

#include <stdexcept>
#include <thread>

DisplayWorker::~DisplayWorker() {
    stop();
}

void DisplayWorker::start() {
    if (this->running.exchange(true)) {
        return; 
    }

    this->workerThread = std::make_unique<std::thread>([this]() {
        this->work();
    });
}

void DisplayWorker::init() {
    this->lcdRenderer->init();
    if(this->touchHandler) {
        this->touchHandler->handleTouch();
    }
    static constexpr const char* kPaths[] = {
        "../img/robot.png",
        "../img/arrow.png",
        "../img/arrowLeft.png",
        "../img/green_circle.png",
        "../img/red_circle.png"
    };

    this->assetMap.clear();

    for (const char* path : kPaths) {
        spdlog::debug("DisplayWorker: loading asset '{}'", path);
        const LoadedImage loadedImage = this->lcdRenderer->loadImage(path);
        this->assetMap.emplace(path, loadedImage);
        spdlog::debug("DisplayWorker: loaded '{}' with id={}", path, loadedImage.id);
    }
}


void DisplayWorker::pollEvents() {
    if (!this->touchHandler) {
        throw std::runtime_error("DisplayWorker: touchHandler is null");
    }
    TouchEvent lastEvent;
    while (auto ev = this->touchHandler->getEvent()) {
        if (ev->type == TouchEventType::Swipe) {
            if (ev->swipe == SwipeDirection::Right) {
                currentScene = (currentScene + 1) % kSceneCount;
            } else if (ev->swipe == SwipeDirection::Left) {
                currentScene = (currentScene + kSceneCount - 1) % kSceneCount;
            } 
        }
        lastEvent = *ev;
    }
    if(lastEvent.type != TouchEventType::None) {
        spdlog::debug("DisplayWorker: last touch event: type={}, x={}, y={}, dx={}, dy={}, swipe={}",
                      static_cast<int>(lastEvent.type),
                      lastEvent.x,
                      lastEvent.y,
                      lastEvent.dx,
                      lastEvent.dy,
                      static_cast<int>(lastEvent.swipe));
        spdlog::debug("DisplayWorker: current scene index: {}", static_cast<int>(currentScene));
    }
}


void DisplayWorker::work() {
    spdlog::info("DisplayWorker: work() entered");
    try {
        this->init();
        while (this->running.load()) {
            this->pollEvents();
            this->updateDisplay();
            this->renderFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    } catch (const std::exception& e) {
        spdlog::error("DisplayWorker: Exception occurred in work(): {}", e.what());
    } catch (...) {
        spdlog::error("DisplayWorker: unknown non-std exception in work()");
    }

    this->running.store(false);
}


void DisplayWorker::drawMainScene() {
    if (!this->lcdRenderer) {
        throw std::runtime_error("DisplayWorker: lcdRenderer is null");
    }

    static constexpr const char* kRobotKey = "../img/robot.png";
    static constexpr const char* kArrowLeftKey = "../img/arrowLeft.png";
    static constexpr const char* kArrowRightKey = "../img/arrow.png";

    const auto robotIt = this->assetMap.find(kRobotKey);
    const auto leftIt = this->assetMap.find(kArrowLeftKey);
    const auto rightIt = this->assetMap.find(kArrowRightKey);

    if (robotIt == this->assetMap.end() ||
        leftIt == this->assetMap.end() ||
        rightIt == this->assetMap.end()) {
        throw std::runtime_error("DisplayWorker: missing asset in assetMap");
    }

    this->lcdRenderer->clear(0xB5B6);

    const int screenW = this->lcdRenderer->getWidth();
    const int screenH = this->lcdRenderer->getHeight();
    const int centerX = screenW / 2;
    const int centerY = screenH / 2;

    const auto& robot = robotIt->second;
    const int robotW = static_cast<int>(robot.width);
    const int robotH = static_cast<int>(robot.height);
    const int robotX = centerX - (robotW / 2);
    const int robotY = centerY - (robotH / 2);
    this->lcdRenderer->drawImage(robot.id, robotX, robotY);

    constexpr int kArrowGap = 8; 

    const auto& arrowLeft = leftIt->second;
    const int leftW = static_cast<int>(arrowLeft.width);
    const int leftH = static_cast<int>(arrowLeft.height);
    const int leftX = robotX - kArrowGap - leftW;
    const int leftY = centerY - (leftH / 2);
    this->lcdRenderer->drawImage(arrowLeft.id, leftX, leftY);

    const auto& arrowRight = rightIt->second;
    const int rightW = static_cast<int>(arrowRight.width);
    const int rightH = static_cast<int>(arrowRight.height);
    const int rightX = robotX + robotW + kArrowGap;
    const int rightY = centerY - (rightH / 2);
    this->lcdRenderer->drawImage(arrowRight.id, rightX, rightY);

    static constexpr const char* kGreeting = "Hello!";
    const int textW = static_cast<int>(std::strlen(kGreeting)) * Font20.Width;
    const int textX = centerX - (textW / 2);
    const int textY = std::min(screenH - Font20.Height - 16, robotY + robotH + 10);
    this->lcdRenderer->drawText(textX, textY, kGreeting, 0x0000, 1, Font20);
}


void DisplayWorker::renderFrame() {
    if (!this->lcdRenderer) {
        throw std::runtime_error("DisplayWorker: lcdRenderer is null");
    }
    this->lcdRenderer->finishDraw();
}


void DisplayWorker::drawConnectionsScene() {
    if (!this->lcdRenderer) {
        throw std::runtime_error("DisplayWorker: lcdRenderer is null");
    }

    static constexpr const char* kRedCircleKey = "../img/red_circle.png";
    static constexpr const char* kGreenCircleKey = "../img/green_circle.png";

    const auto redIt = this->assetMap.find(kRedCircleKey);
    const auto greenIt = this->assetMap.find(kGreenCircleKey);
    if (redIt == this->assetMap.end() || greenIt == this->assetMap.end()) {
        throw std::runtime_error("DisplayWorker: missing circle asset in assetMap");
    }

    this->lcdRenderer->clear(0xB5B6);

    const int screenW = this->lcdRenderer->getWidth();
    const int screenH = this->lcdRenderer->getHeight();
    const int centerX = screenW / 2;

    static constexpr const char* kTitle = "Connections";
    const int titleW = static_cast<int>(std::strlen(kTitle)) * Font20.Width;
    this->lcdRenderer->drawText(centerX - (titleW / 2), 28, kTitle, 0x0000, 1, Font20);

    struct RowSpec {
        const char* label;
        SignalClient client;
    };

    static constexpr RowSpec kRows[] = {
        {"Telemetry",    SignalClient::TELEMETRY},
        {"Camera",       SignalClient::CAMERA},
        {"Conversation", SignalClient::CONVERSATION},
    };

    const auto& redAsset = redIt->second;
    const auto& greenAsset = greenIt->second;

    const int startY = 72;
    const int rowStepY = 44;
    const int gapBetweenLabelAndCircle = 12;

    for (std::size_t i = 0; i < std::size(kRows); ++i) {
        const auto& row = kRows[i];
        const auto sig = SignalContext::getInstance().getSignal(row.client);
        const bool isActive = sig.has_value() && sig->active;

        const auto& circleAsset = isActive ? greenAsset : redAsset;
        const int circleW = static_cast<int>(circleAsset.width);
        const int circleH = static_cast<int>(circleAsset.height);

        const int labelW = static_cast<int>(std::strlen(row.label)) * Font16.Width;
        const int totalRowW = labelW + gapBetweenLabelAndCircle + circleW;

        const int rowLeftX = centerX - (totalRowW / 2);
        const int rowCenterY = startY + static_cast<int>(i) * rowStepY + (circleH / 2);

        const int textY = rowCenterY - (Font16.Height / 2);
        const int circleY = rowCenterY - (circleH / 2);
        const int circleX = rowLeftX + labelW + gapBetweenLabelAndCircle;

        this->lcdRenderer->drawText(rowLeftX, textY, row.label, 0x0000, 1, Font16);
        this->lcdRenderer->drawImage(circleAsset.id, circleX, circleY);
    }
}

void DisplayWorker::updateDisplay() {
    switch (currentScene) {
        case 0:
            this->drawMainScene();
            break;
        case 1:
            this->drawConnectionsScene();
            break;
        default:
            spdlog::warn("DisplayWorker: unknown scene index {}", static_cast<int>(currentScene));
            break;
    }

}

void DisplayWorker::stop() {
    this->running.store(false);

    if (this->workerThread && this->workerThread->joinable()) {
        this->workerThread->join();
    }
}