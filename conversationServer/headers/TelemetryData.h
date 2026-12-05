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

struct TelemetryData {
    OrientationData orientationData;
    BarometerData barometerData;
};