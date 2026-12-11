#include "Ina219.h"
#include <algorithm>
#include <stdexcept>

Ina219::Ina219(std::shared_ptr<I2CBus> i2cBus, const Config& cfg)
    : i2cBus_(std::move(i2cBus))
    , cfg_(cfg) {
    if (!i2cBus_) {
        throw std::invalid_argument("Ina219: i2cBus is null");
    }
    powerLsbW_ = (cfg_.currentLsbMa / 1000.0) * 20.0;
}

uint16_t Ina219::readRegU16(uint8_t reg) {
    return i2cBus_->readReg16BE(reg);
}

int16_t Ina219::readRegS16(uint8_t reg) {
    return static_cast<int16_t>(readRegU16(reg));
}

void Ina219::writeRegU16(uint8_t reg, uint16_t value) {
    i2cBus_->writeReg16BE(reg, value);
}

void Ina219::init() {
    writeRegU16(kRegCalibration, cfg_.calibrationValue);

    const uint16_t configWord =
        (static_cast<uint16_t>(cfg_.busRange) << 13) |
        (static_cast<uint16_t>(cfg_.gain) << 11) |
        (static_cast<uint16_t>(cfg_.busAdc) << 7) |
        (static_cast<uint16_t>(cfg_.shuntAdc) << 3) |
        static_cast<uint16_t>(cfg_.mode);

    writeRegU16(kRegConfig, configWord);
}

float Ina219::getShuntVoltageMv() {
    const int16_t raw = readRegS16(kRegShuntVolt);
    return static_cast<float>(raw) * 0.01f;
}

float Ina219::getBusVoltageV() {
    const uint16_t raw = readRegU16(kRegBusVolt);
    const uint16_t shifted = raw >> 3;
    return static_cast<float>(shifted) * 0.004f;
}

float Ina219::getCurrentMa() {
    const int16_t raw = readRegS16(kRegCurrent);
    return static_cast<float>(raw) * static_cast<float>(cfg_.currentLsbMa);
}

float Ina219::getPowerW() {
    const int16_t raw = readRegS16(kRegPower);
    return static_cast<float>(raw) * static_cast<float>(powerLsbW_);
}

float Ina219::getBatteryPercent1S(float minV, float maxV) {
    if (maxV <= minV) {
        return 0.0f;
    }
    const float v = getBusVoltageV();
    const float pct = ((v - minV) / (maxV - minV)) * 100.0f;
    return std::clamp(pct, 0.0f, 100.0f);
}