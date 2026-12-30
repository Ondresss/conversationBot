#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

class I2CBus {
public:
    I2CBus(int bus, int address, std::shared_ptr<std::mutex> mutex, int flags = 0);
    ~I2CBus();

    [[nodiscard]] int address() const noexcept { return address_; }
    [[nodiscard]] bool isOpen() const noexcept { return handle_ >= 0; }

    void writeByte(uint8_t value);
    void writeReg8(uint8_t reg, uint8_t value);
    void writeReg16BE(uint8_t reg, uint16_t value);

    [[nodiscard]] uint8_t readByte();
    [[nodiscard]] uint8_t readReg8(uint8_t reg);
    [[nodiscard]] uint16_t readReg16BE(uint8_t reg);
    [[nodiscard]] std::vector<uint8_t> readBlock(uint8_t reg, std::size_t length);

private:
    void cleanup() noexcept;
    void checkLgI2c(int rc, const char* func);
    std::shared_ptr<std::mutex> mutex = nullptr;
    int flags_ = 0;
    int bus_{-1};
    int address_{-1};
    int handle_{-1};
};