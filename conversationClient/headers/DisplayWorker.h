#pragma once

#include "IWorker.h"
#include "../modules/lcdRenderer/LcdRenderer.h"
#include "../modules/lcdRenderer/IRenderer.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <spdlog/spdlog.h>
#include "../modules/lcdRenderer/Fonts/fonts.h"
#include "../modules/touchHandler/TouchHandler.h"
#include "SignalContext.h"
class DisplayWorker : public IWorker {
public:
    explicit DisplayWorker(std::shared_ptr<LcdRenderer> renderer,
                           std::shared_ptr<TouchHandler> touchHandler = nullptr)
        : lcdRenderer(std::move(renderer)), touchHandler(std::move(touchHandler)) {
        if (!lcdRenderer) {
            throw std::invalid_argument("DisplayWorker: lcdRenderer cannot be null");
        }
    }
    ~DisplayWorker() override;

    void start() override;
    void stop() override;
    void work() override;

private:
    void init();
    void updateDisplay();
    void renderFrame();
    void pollEvents();

    void drawMainScene();
    void drawConnectionsScene();

    std::shared_ptr<LcdRenderer> lcdRenderer = nullptr;
    std::unordered_map<std::string, LoadedImage> assetMap;
    std::atomic<bool> running{false};
    std::shared_ptr<TouchHandler> touchHandler = nullptr;
    uint8_t currentScene = 0;
    static constexpr uint8_t kSceneCount = 2;
};