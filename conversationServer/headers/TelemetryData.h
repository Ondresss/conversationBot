#pragma once
#include <cstdint>

struct OrientationData {
    float roll;
    float pitch;
    float yaw;
};

struct BarometerData {
    float pressure;
    float temperature;
};

struct BatteryData {
    float percent;
    float voltageV;
};

struct TelemetryData {
    OrientationData orientationData;
    BarometerData barometerData;
    BatteryData batteryData;
};
