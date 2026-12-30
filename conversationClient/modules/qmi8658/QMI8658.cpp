#include "QMI8658.h"

#include <chrono>
#include <stdexcept>
#include <thread>

namespace {
constexpr uint8_t CHIP_ID_QMI8658 = 0x05;
constexpr uint8_t CTRL1_INIT      = 0x60;
constexpr uint8_t CTRL2_2G_1000HZ = 0x03; 
constexpr uint8_t CTRL3_1024_1000 = 0x63; 
constexpr uint8_t CTRL7_ACCGYR_EN = 0x83; 
} 

QMI8658::QMI8658(std::shared_ptr<I2CBus> bus) : bus_(std::move(bus)) {
    if (!bus_) {
        throw std::invalid_argument("QMI8658: I2CBus must not be null");
    }
}

bool QMI8658::init() {
    uint8_t whoAmI = 0x00;
    for (int retry = 0; retry < 5 && whoAmI != CHIP_ID_QMI8658; ++retry) {
        whoAmI = bus_->readReg8(REG_WHO_AM_I);
    }
    if (whoAmI != CHIP_ID_QMI8658) {
        return false;
    }

    bus_->writeReg8(REG_CTRL1, CTRL1_INIT);
    bus_->writeReg8(REG_CTRL2, CTRL2_2G_1000HZ);
    bus_->writeReg8(REG_CTRL3, CTRL3_1024_1000);
    bus_->writeReg8(REG_CTRL7, CTRL7_ACCGYR_EN);

    calibrateGyroAccOffset();
    return true;
}

void QMI8658::calibrateGyroAccOffset() {
    int32_t sumGx = 0, sumGy = 0, sumGz = 0;
    int32_t sumAx = 0, sumAy = 0, sumAz = 0;

    gyroOffset_ = {0, 0, 0};
    accOffset_  = {0, 0, 0};

    for (int i = 0; i < 32; ++i) {
        Vec3i16 g{};
        Vec3i16 a{};
        if (!readGyro(g) || !readAccel(a)) {
            continue;
        }
        sumGx += g.x; sumGy += g.y; sumGz += g.z;
        sumAx += a.x; sumAy += a.y; sumAz += a.z;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    gyroOffset_.x = static_cast<int16_t>(sumGx >> 5);
    gyroOffset_.y = static_cast<int16_t>(sumGy >> 5);
    gyroOffset_.z = static_cast<int16_t>(sumGz >> 5);

    accOffset_.x = static_cast<int16_t>(sumAx >> 5);
    accOffset_.y = static_cast<int16_t>(sumAy >> 5);
    accOffset_.z = static_cast<int16_t>((sumAz >> 5) - 980);
}

bool QMI8658::readAccel(Vec3i16& out) {
    auto buf = bus_->readBlock(REG_AX_L, 6);
    if (buf.size() < 6) {
        return false;
    }
    int16_t rawX = static_cast<int16_t>((static_cast<uint16_t>(buf[1]) << 8) | buf[0]);
    int16_t rawY = static_cast<int16_t>((static_cast<uint16_t>(buf[3]) << 8) | buf[2]);
    int16_t rawZ = static_cast<int16_t>((static_cast<uint16_t>(buf[5]) << 8) | buf[4]);

    out.x = static_cast<int16_t>(rawX - accOffset_.x);
    out.y = static_cast<int16_t>(rawY - accOffset_.y);
    out.z = static_cast<int16_t>(rawZ - accOffset_.z);
    return true;
}

bool QMI8658::readGyro(Vec3i16& out) {
    auto buf = bus_->readBlock(REG_GX_L, 6);
    if (buf.size() < 6) {
        return false;
    }
    int16_t rawX = static_cast<int16_t>((static_cast<uint16_t>(buf[1]) << 8) | buf[0]);
    int16_t rawY = static_cast<int16_t>((static_cast<uint16_t>(buf[3]) << 8) | buf[2]);
    int16_t rawZ = static_cast<int16_t>((static_cast<uint16_t>(buf[5]) << 8) | buf[4]);

    out.x = static_cast<int16_t>(rawX - gyroOffset_.x);
    out.y = static_cast<int16_t>(rawY - gyroOffset_.y);
    out.z = static_cast<int16_t>(rawZ - gyroOffset_.z);
    return true;
}

float QMI8658::readTemp() {
    auto buf = bus_->readBlock(REG_TEMP_L, 2);
    if (buf.size() < 2) {
        return 0.0f;
    }
    int16_t raw = static_cast<int16_t>((static_cast<uint16_t>(buf[1]) << 8) | buf[0]);
    return static_cast<float>(raw) / 256.0f;
}