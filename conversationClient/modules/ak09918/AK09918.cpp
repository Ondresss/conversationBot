#include "AK09918.h"
#include <stdexcept>

AK09918::AK09918(std::shared_ptr<I2CBus> bus) : bus_(std::move(bus)) {
    if (!bus_) {
        throw std::invalid_argument("AK09918: I2CBus must not be null");
    }
}

bool AK09918::init(uint8_t mode) {
    uint8_t wia2 = bus_->readReg8(REG_WIA2);
    if (wia2 != 0x0C) {
        return false;
    }
    bus_->writeReg8(REG_CNTL2, mode);
    return true;
}

bool AK09918::readData(Vec3i16& out) {
    auto buf = bus_->readBlock(REG_HXL, 8);
    if (buf.size() < 8) {
        return false;
    }

    int16_t rawX = static_cast<int16_t>((static_cast<uint16_t>(buf[1]) << 8) | buf[0]);
    int16_t rawY = static_cast<int16_t>((static_cast<uint16_t>(buf[3]) << 8) | buf[2]);
    int16_t rawZ = static_cast<int16_t>((static_cast<uint16_t>(buf[5]) << 8) | buf[4]);

    if (buf[7] & HOFL_BIT) {
        return false; 
    }

    out.x = static_cast<int16_t>(rawX - offset_.x);
    out.y = static_cast<int16_t>(rawY - offset_.y);
    out.z = static_cast<int16_t>(rawZ - offset_.z);
    return true;
}