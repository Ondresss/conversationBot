#pragma once
#include <string>
enum class TelemetryType {
    NONE = 0,
    IMU = 1,
    INA219 = 2
};
inline std::string toStringTelemetryType(TelemetryType type) {
    switch (type) {
        case TelemetryType::NONE: return "NONE";
        case TelemetryType::IMU: return "IMU";
        case TelemetryType::INA219: return "INA219";
        default: return "UNKNOWN";
    }
}