#include "../headers/TelemetryWorker.h"
#include <cstdint>
#include <memory>
#include <thread>


void TelemetryWorker::start() {
    this->running = true;
    
    this->workerThread = std::make_unique<std::thread>([this]() {
        this->work();
    });
}


void TelemetryWorker::work() {
    while (this->running) {
        this->fetchFromSensor();
    }
}


void TelemetryWorker::stop() {
    this->running = false;
    
    if (this->workerThread->joinable()) {
        this->workerThread->join();
    }
}

TelemetryWorker::TelemetryWorker(
    const std::tuple<TelemetryType, std::shared_ptr<BaseSensorConfig>>& s,
    std::shared_ptr<TelemetryContext> context,
    std::shared_ptr<I2CBusFactory> i2cBusFactory) {

    auto [type, config] = s;
    if (!context) {
        throw std::invalid_argument("TelemetryWorker: context is null");
    }

    switch (type) {
        case TelemetryType::IMU: {
            auto imuCfg = std::dynamic_pointer_cast<IMUSensorConfig>(config);
            if (!imuCfg) {
                throw std::runtime_error("TelemetryWorker: invalid IMUSensorConfig");
            }
            auto i2cBusMag = i2cBusFactory->create(1,0x0c,0);
            auto i2cBusGyro = i2cBusFactory->create(1,0x6b,0);
            this->sensor = std::make_unique<IMUSensor>(i2cBusMag,i2cBusGyro, context, imuCfg);
            break;
        }
        case TelemetryType::INA219: {
            if (!i2cBusFactory) {
                throw std::runtime_error("TelemetryWorker: i2cBusFactory is null");
            }
            auto inaCfg = std::dynamic_pointer_cast<INA219SensorConfig>(config);
            if (!inaCfg) {
                throw std::runtime_error("TelemetryWorker: invalid INA219SensorConfig");
            }
            auto i2cBus = i2cBusFactory->create(1, 0x43, 0);
            this->sensor = std::make_unique<INA219Sensor>(i2cBus, context, inaCfg);
            break;
        }
        default:
            throw std::runtime_error("TelemetryWorker: Unsupported sensor type");
    }
}

void TelemetryWorker::fetchFromSensor() {
    if(this->sensor) {
        this->sensor->update();
    } else {
        throw std::runtime_error("TelemetryWorker: No sensor initialized");
    } 
}