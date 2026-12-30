#include "I2CBus.h"

#include <lgpio.h>
#include <memory>
#include <stdexcept>
#include <string>


void I2CBus::checkLgI2c(int rc, const char* func) {
    if (rc < 0) {
        throw std::runtime_error(
            std::string(func) + " failed: " + std::to_string(rc) + " (" + lguErrorText(rc) + ")"
        );
    }
}

I2CBus::I2CBus(int bus, int address, std::shared_ptr<std::mutex> mutex, int flags)
    : bus_(bus), address_(address), flags_(flags), mutex(mutex) {
    if (!mutex) {
        throw std::invalid_argument("I2CBus mutex must not be null");
    }
    std::lock_guard<std::mutex> lock(*mutex);
    int h = lgI2cOpen(bus_, address_, flags_);
    this->checkLgI2c(h, "lgI2cOpen");
    handle_ = h;
}

void I2CBus::cleanup() noexcept {
    if (handle_ >= 0) {
        lgI2cClose(handle_);
        handle_ = -1;
    }
}

I2CBus::~I2CBus() {
    this->cleanup();
}


void I2CBus::writeByte(uint8_t value) {
    std::lock_guard<std::mutex> lock(*this->mutex);
    int rc = lgI2cWriteByte(handle_, value);
    checkLgI2c(rc, "lgI2cWriteByte");
}

void I2CBus::writeReg8(uint8_t reg, uint8_t value) {
    std::lock_guard<std::mutex> lock(*this->mutex);
    int rc = lgI2cWriteByteData(handle_, reg, value);
    checkLgI2c(rc, "lgI2cWriteByteData");
}

void I2CBus::writeReg16BE(uint8_t reg, uint16_t value) {
    std::lock_guard<std::mutex> lock(*this->mutex);
    uint8_t buf[2] = {
        static_cast<uint8_t>((value >> 8) & 0xFFU),
        static_cast<uint8_t>(value & 0xFFU)
    };
    int rc = lgI2cWriteI2CBlockData(handle_, reg, reinterpret_cast<char*>(buf), sizeof(buf));
    checkLgI2c(rc, "lgI2cWriteI2CBlockData");
}

uint8_t I2CBus::readByte() {
    std::lock_guard<std::mutex> lock(*this->mutex);
    int rc = lgI2cReadByte(handle_);
    checkLgI2c(rc, "lgI2cReadByte");
    return static_cast<uint8_t>(rc);
}

uint8_t I2CBus::readReg8(uint8_t reg) {
    std::lock_guard<std::mutex> lock(*this->mutex);
    int rc = lgI2cReadByteData(handle_, reg);
    this->checkLgI2c(rc, "lgI2cReadByteData");
    return static_cast<uint8_t>(rc);
}

uint16_t I2CBus::readReg16BE(uint8_t reg) {
    std::vector<uint8_t> data = this->readBlock(reg, 2);
    if (data.size() < 2) {
        throw std::runtime_error("readReg16BE: expected 2 bytes from I2C");
    }
    return static_cast<uint16_t>((static_cast<uint16_t>(data[0]) << 8) | data[1]);
}

std::vector<uint8_t> I2CBus::readBlock(uint8_t reg, std::size_t length) {
    if (length == 0) {
        return {};
    }
    if (length > 32) {
        throw std::invalid_argument("readBlock length exceeds 32 bytes for lgI2cReadI2CBlockData");
    }

    std::lock_guard<std::mutex> lock(*this->mutex);
    std::vector<char> raw(length);
    int rc = lgI2cReadI2CBlockData(handle_, reg, raw.data(), static_cast<int>(length));
    this->checkLgI2c(rc, "lgI2cReadI2CBlockData");

    std::vector<uint8_t> out(static_cast<std::size_t>(rc));
    for (int i = 0; i < rc; ++i) {
        out[static_cast<std::size_t>(i)] = static_cast<uint8_t>(raw[static_cast<std::size_t>(i)]);
    }
    return out;
}