#pragma once

#include <cstdint>
#include <memory>
#include <mutex>
#include "../i2cBus/I2CBus.h"

class Ina219 {
public:
    enum class BusVoltageRange : uint16_t {
        Range16V = 0x00,
        Range32V = 0x01
    };

    enum class Gain : uint16_t {
        Div1_40mV  = 0x00,
        Div2_80mV  = 0x01,
        Div4_160mV = 0x02,
        Div8_320mV = 0x03
    };

    enum class AdcResolution : uint16_t {
        Res12Bit1S   = 0x03,
        Res12Bit2S   = 0x09,
        Res12Bit4S   = 0x0A,
        Res12Bit8S   = 0x0B,
        Res12Bit16S  = 0x0C,
        Res12Bit32S  = 0x0D,
        Res12Bit64S  = 0x0E,
        Res12Bit128S = 0x0F
    };

    enum class Mode : uint16_t {
        PowerDown          = 0x00,
        ShuntTriggered     = 0x01,
        BusTriggered       = 0x02,
        ShuntBusTriggered  = 0x03,
        AdcOff             = 0x04,
        ShuntContinuous    = 0x05,
        BusContinuous      = 0x06,
        ShuntBusContinuous = 0x07
    };

    struct Config {
        double shuntOhms{0.01};
        double currentLsbMa{0.1524};
        uint16_t calibrationValue{26868};
        BusVoltageRange busRange{BusVoltageRange::Range16V};
        Gain gain{Gain::Div2_80mV};
        AdcResolution busAdc{AdcResolution::Res12Bit32S};
        AdcResolution shuntAdc{AdcResolution::Res12Bit32S};
        Mode mode{Mode::ShuntBusContinuous};
    };

    explicit Ina219(std::shared_ptr<I2CBus> i2cBus, const Config& cfg);

    void init();

    float getShuntVoltageMv();
    float getBusVoltageV();
    float getCurrentMa();
    float getPowerW();
    float getBatteryPercent1S(float minV = 3.0f, float maxV = 4.2f);

private:
    static constexpr uint8_t kRegConfig      = 0x00;
    static constexpr uint8_t kRegShuntVolt   = 0x01;
    static constexpr uint8_t kRegBusVolt     = 0x02;
    static constexpr uint8_t kRegPower       = 0x03;
    static constexpr uint8_t kRegCurrent     = 0x04;
    static constexpr uint8_t kRegCalibration = 0x05;

    uint16_t readRegU16(uint8_t reg);
    int16_t readRegS16(uint8_t reg);
    void writeRegU16(uint8_t reg, uint16_t value);

    std::shared_ptr<I2CBus> i2cBus_;
    Config cfg_;
    double powerLsbW_{0.0};
};