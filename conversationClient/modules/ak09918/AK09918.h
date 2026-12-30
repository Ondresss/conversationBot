#pragma once

#include "../i2cBus/I2CBus.h"
#include <cstdint>
#include <memory>

struct Vec3i16 {
    int16_t x = 0;
    int16_t y = 0;
    int16_t z = 0;
};

class AK09918 {
public:
    static constexpr uint8_t I2C_ADDR = 0x0C;
    static constexpr uint8_t REG_WIA2 = 0x01;
    static constexpr uint8_t REG_HXL  = 0x11;
    static constexpr uint8_t REG_CNTL2 = 0x31;
    static constexpr uint8_t HOFL_BIT = 0x08;
    static constexpr uint8_t CONTINUOUS_20HZ = 0x04;

    explicit AK09918(std::shared_ptr<I2CBus> bus);

    bool init(uint8_t mode = CONTINUOUS_20HZ);
    bool readData(Vec3i16& out);

    void setOffset(const Vec3i16& offset) { offset_ = offset; }

private:
    std::shared_ptr<I2CBus> bus_;
    Vec3i16 offset_{-188, 49, 35}; 
};