#pragma once
#include "ISensor.h"
#include "SensorConfig.h"
#include <memory>
#include <stdexcept>
#include <tuple>
#include "TelemetryContext.h"
#include <chrono>
#include <thread>
#include "../modules/ina219/Ina219.h"
class INA219Sensor : public ISensor {
public:
    INA219Sensor(std::shared_ptr<I2CBus> i2cBus,std::shared_ptr<TelemetryContext> telemetryContext,std::shared_ptr<INA219SensorConfig> config) 
    : voltageInterval(voltageInterval),sensorConfig(config),telemetryContext(telemetryContext) {
        if(!i2cBus) throw std::runtime_error("INA219 has i2cBus null");
        if(!config) throw std::runtime_error("INA219 doesnt have config");
        if(!telemetryContext) throw std::runtime_error("INA219 doesnt have context is null");
        this->ina219 = std::make_unique<Ina219>(std::move(i2cBus),config->cfg);
        this->init();
    }
    void update() override;
private:
    void init();
    std::unique_ptr<Ina219> ina219 = nullptr;
    std::tuple<float,float> voltageInterval;
    std::shared_ptr<INA219SensorConfig> sensorConfig = nullptr;
    std::shared_ptr<TelemetryContext> telemetryContext = nullptr;
};