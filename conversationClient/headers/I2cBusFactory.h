#pragma once

#include "../modules/i2cBus/I2CBus.h"

#include <memory>
#include <mutex>
#include <unordered_map>

class I2CBusFactory {
public:
    std::shared_ptr<std::mutex> getBusMutex(int bus) {
        std::lock_guard<std::mutex> lock(registryMutex_);
        auto& mtx = busMutexes_[bus];
        if (!mtx) {
            mtx = std::make_shared<std::mutex>();
        }
        return mtx;
    }

    std::shared_ptr<I2CBus> create(int bus, int address, int flags = 0) {
        auto mtx = getBusMutex(bus);
        return std::make_shared<I2CBus>(bus, address, mtx, flags);
    }

private:
    std::mutex registryMutex_;
    std::unordered_map<int, std::shared_ptr<std::mutex>> busMutexes_;
};