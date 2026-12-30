#pragma once
#include "../modules/ina219/Ina219.h"
struct BaseSensorConfig {
    virtual ~BaseSensorConfig() = default;
    float updateRateHz = 100.0f;
};

struct IMUSensorConfig : public BaseSensorConfig {
    float accelRangeG = 2.0f;
    float gyroRangeDPS = 250.0f;
    float magRangeUT = 4800.0f;
};

struct INA219SensorConfig : public BaseSensorConfig {
    float lVoltage = 3.3f;
    float uVoltage = 4.2f;
    Ina219::Config cfg;
};

struct LPS22HBSensorConfig : public BaseSensorConfig {

};