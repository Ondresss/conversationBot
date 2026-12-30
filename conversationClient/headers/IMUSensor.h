#pragma once
#include "SensorConfig.h"
#include "TelemetryData.h"
#include "ISensor.h"
#include "TelemetryContext.h"
#include <cstddef>
#include <memory>
#include <stdexcept>
#include "../modules/imu/IMU.h"
#include <chrono>
#include <thread>
class IMUSensor : public ISensor {
private:
    float temperature;
    std::shared_ptr<TelemetryContext> telemetryContext = nullptr;
    std::shared_ptr<IMUSensorConfig> sensorConfig = nullptr;
    std::unique_ptr<IMU> imu = nullptr;
public:
    IMUSensor(std::shared_ptr<I2CBus> ak09918I2cBus,
        std::shared_ptr<I2CBus> qmi8658I2cBus,
        std::shared_ptr<TelemetryContext> telemetryContext,
        std::shared_ptr<IMUSensorConfig> config) 
    : temperature(0.0f),telemetryContext(telemetryContext),sensorConfig(config) {
        if(!telemetryContext) throw std::runtime_error("IMUSensor: Cannot continue because context wasnt initialized");
        if(!config) throw std::runtime_error("IMUSensor: Cannot continue because config wasnt initialized");
        if(!ak09918I2cBus || !qmi8658I2cBus) throw std::runtime_error("IMUSensor doesnt have all the I2c buses possible NULL");
        this->imu = std::make_unique<IMU>(std::move(qmi8658I2cBus),std::move(ak09918I2cBus));
    }
    void update() override;
    OrientationData calculateOrientationAngles();

    float getTemperature() const {
        return temperature;
    }

};