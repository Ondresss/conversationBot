#pragma once
#include "IMUSensor.h"
#include "TelemetryContext.h"
#include "TelemetryData.h"
#include "TelemetryType.h"
#include <atomic>
#include <memory>
#include <thread>
#include <tuple>
#include <vector>
#include "IWorker.h"
#include "SensorConfig.h"
#include <unordered_map>
#include <thread>
#include "I2cBusFactory.h"
#include "INA219Sensor.h"
#include <tuple>
#include "TelemetryContext.h"
class TelemetryWorker : public IWorker {
public:
    TelemetryWorker(const std::tuple<TelemetryType, std::shared_ptr<BaseSensorConfig>>& s,
    std::shared_ptr<TelemetryContext> context,
    std::shared_ptr<I2CBusFactory> i2cBusFactory);
    void fetchFromSensor();
    void start() override;
    void stop() override;
    void work() override;
private:
    std::unique_ptr<ISensor> sensor = nullptr;
};