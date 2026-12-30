#pragma once

#include "../i2cBus/I2CBus.h"
#include "../ak09918/AK09918.h"
#include <cstdint>
#include <memory>

class QMI8658 {
public:
    static constexpr uint8_t DEFAULT_ADDR = 0x6B;

    static constexpr uint8_t REG_WHO_AM_I = 0x00;
    static constexpr uint8_t REG_CTRL1    = 0x02;
    static constexpr uint8_t REG_CTRL2    = 0x03;
    static constexpr uint8_t REG_CTRL3    = 0x04;
    static constexpr uint8_t REG_CTRL7    = 0x08;
    static constexpr uint8_t REG_TEMP_L   = 0x33;
    static constexpr uint8_t REG_AX_L     = 0x35;
    static constexpr uint8_t REG_GX_L     = 0x3B;

    explicit QMI8658(std::shared_ptr<I2CBus> bus);

    bool init();
    bool readAccel(Vec3i16& out);
    bool readGyro(Vec3i16& out);
    float readTemp();

private:
    void calibrateGyroAccOffset();

    std::shared_ptr<I2CBus> bus_;
    Vec3i16 gyroOffset_{0, 0, 0};
    Vec3i16 accOffset_{0, 0, 0};
};