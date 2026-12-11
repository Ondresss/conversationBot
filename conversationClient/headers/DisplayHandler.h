#pragma once
#include "DisplayWorker.h"
#include <memory>
#include "../modules/lcdRenderer/LcdRenderer.h"
class DisplayHandler {
public:
    DisplayHandler(std::shared_ptr<LcdRenderer> renderer, std::shared_ptr<TouchHandler> touchHandler) : displayWorker(std::make_unique<DisplayWorker>(renderer, touchHandler)) {
        if (!displayWorker) {
            throw std::invalid_argument("DisplayHandler: displayWorker cannot be null");
        }
    }
    void run();
private:
    std::unique_ptr<DisplayWorker> displayWorker = nullptr;
};