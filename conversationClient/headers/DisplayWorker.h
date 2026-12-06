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

class DisplayWorker : public IWorker {
public:
    explicit DisplayWorker(std::shared_ptr<LcdRenderer> renderer);
    ~DisplayWorker() override;

    void start() override;
    void stop() override;
    void work() override;

private:
    void init();
    void updateDisplay();
    void renderFrame();

    std::shared_ptr<LcdRenderer> lcdRenderer = nullptr;
    std::unordered_map<std::string, std::size_t> assetMap;
    std::atomic<bool> running{false};
};