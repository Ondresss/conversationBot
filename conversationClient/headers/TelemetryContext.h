#pragma once
#include "TelemetryData.h"
#include <mutex>
class TelemetryContext {
public:
    void update(const OrientationData& orientationData);
    void update(const BarometerData& barometerData);
    void update(const BatteryData& batteryData);
    const TelemetryData& fetchData();

private:
    TelemetryData data;
    std::mutex dataMutex;
};