#include "../headers/INA219Sensor.h"

void INA219Sensor::init() {
    if (!this->ina219 || !this->sensorConfig || !this->telemetryContext) {
        throw std::runtime_error("INA219Sensor dependencies must not be null");
    }
    this->ina219->init();
}

void INA219Sensor::update() {
    if (!this->ina219 || !this->sensorConfig || !this->telemetryContext) {
        throw std::runtime_error("NULL in INA219 sensor update");
    }

    const float voltage = this->ina219->getBusVoltageV();
    const float percent = this->ina219->getBatteryPercent1S(
        this->sensorConfig->lVoltage,
        this->sensorConfig->uVoltage
    );

    this->telemetryContext->update(BatteryData{
        .percent = percent,
        .voltageV = voltage
    });

    const float rate = this->sensorConfig->updateRateHz;
    const float sleepTime = (rate > 0.0f) ? (1.0f / rate) : 5.0f;
    std::this_thread::sleep_for(std::chrono::duration<float>(sleepTime));
}