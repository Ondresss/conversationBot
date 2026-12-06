#pragma once

#include "../devConfigLgpio/DevConfigLgpio.h"

#include <cstdint>
#include <vector>

enum class LcdScanDir : uint8_t {
    Horizontal = 0,
    Vertical = 1
};

class Lcd1In28 {
public:
    static constexpr uint16_t kWidth = 240;
    static constexpr uint16_t kHeight = 240;

    explicit Lcd1In28(const DevConfigLgpio& dev, LcdScanDir scanDir = LcdScanDir::Horizontal);

    void init();
    void setBacklight(bool on) const;
    void setWindows(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd) const;
    void fillScreen(uint16_t colorRgb565) const;
    void fillWindow(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd, uint16_t colorRgb565) const;
    void displayBuffer(const std::vector<uint16_t>& pixelsRgb565) const;

    static constexpr uint16_t makeRgb565(uint8_t r, uint8_t g, uint8_t b) {
        return static_cast<uint16_t>(((r & 0xF8U) << 8) | ((g & 0xFCU) << 3) | (b >> 3));
    }

private:
    void reset() const;
    void writeCommand(uint8_t cmd) const;
    void writeDataByte(uint8_t data) const;
    void writeDataBytes(const uint8_t* data, std::size_t size) const;
    void writeDataBytes(const std::vector<uint8_t>& data) const;
    void initReg() const;

    const DevConfigLgpio& dev_;
    LcdScanDir scanDir_;
};