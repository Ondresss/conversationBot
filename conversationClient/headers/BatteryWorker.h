#pragma once
#include "IWorker.h"
#include "../modules/ina219/Ina219.h"
#include <memory>
class BatteryWorker : public IWorker {
public:
    explicit BatteryWorker(std::shared_ptr<Ina219> ina219) : ina219(std::move(ina219)) {}
    void start() override;
    void stop() override;
    void work() override;
private:
    std::shared_ptr<Ina219> ina219 = nullptr;
};