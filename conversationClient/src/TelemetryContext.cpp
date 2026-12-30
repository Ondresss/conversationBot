#include "../headers/TelemetryContext.h"
#include <mutex>

void TelemetryContext::update(const OrientationData& orientationData) {
    std::lock_guard<std::mutex> lock(this->dataMutex);

    this->data.orientationData = orientationData;
}

void TelemetryContext::update(const BatteryData& batteryData) {
    std::lock_guard<std::mutex> lock(this->dataMutex);

    this->data.batteryData = batteryData;
}


void TelemetryContext::update(const BarometerData& barometerData) {
    std::lock_guard<std::mutex> lock(this->dataMutex);

    this->data.barometerData = barometerData;
}

const TelemetryData& TelemetryContext::fetchData() {
    std::lock_guard<std::mutex> lock(this->dataMutex);
    return this->data;
}