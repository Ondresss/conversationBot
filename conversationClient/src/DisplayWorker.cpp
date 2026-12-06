#include "../headers/DisplayWorker.h"

#include <stdexcept>
#include <thread>

DisplayWorker::DisplayWorker(std::shared_ptr<LcdRenderer> renderer)
    : lcdRenderer(std::move(renderer)) {
    if (!lcdRenderer) {
        throw std::invalid_argument("DisplayWorker: lcdRenderer cannot be null");
    }
}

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
    static constexpr const char* kPaths[] = {
        "../img/robot.png",
        "../img/arrow.png",
        "../img/arrowLeft.png",
    };

    this->assetMap.clear();

    for (const char* path : kPaths) {
        spdlog::debug("DisplayWorker: loading asset '{}'", path);
        const std::size_t id = this->lcdRenderer->loadImage(path);
        this->assetMap.emplace(path, id);
        spdlog::debug("DisplayWorker: loaded '{}' with id={}", path, id);
    }
}

void DisplayWorker::work() {
    spdlog::info("DisplayWorker: work() entered");
    try {
        this->init();
        while (this->running.load()) {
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

void DisplayWorker::renderFrame() {
    if (!this->lcdRenderer) {
        throw std::runtime_error("DisplayWorker: lcdRenderer is null");
    }
    this->lcdRenderer->finishDraw();
}

void DisplayWorker::updateDisplay() {
    if (!this->lcdRenderer) {
        throw std::runtime_error("DisplayWorker: lcdRenderer is null");
    }

    static constexpr const char* kRobotKey = "../img/robot.png";
    const auto it = this->assetMap.find(kRobotKey);
    if (it == this->assetMap.end()) {
        throw std::runtime_error("DisplayWorker: missing asset in assetMap");
    }

    this->lcdRenderer->clear(0xB5B6);
    const int x = this->lcdRenderer->getWidth() / 2 - 80;
    const int y = this->lcdRenderer->getHeight() / 2 - 80;
    this->lcdRenderer->drawImage(it->second, x, y);
}

void DisplayWorker::stop() {
    this->running.store(false);

    if (this->workerThread && this->workerThread->joinable()) {
        this->workerThread->join();
    }
}