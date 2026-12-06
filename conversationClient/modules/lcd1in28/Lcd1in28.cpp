#include "Lcd1in28.h"

#include <stdexcept>

constexpr uint8_t kCmdSleepOut = 0x11;
constexpr uint8_t kCmdDisplayOff = 0x28;
constexpr uint8_t kCmdDisplayOn = 0x29;
constexpr uint8_t kCmdCaset = 0x2A;
constexpr uint8_t kCmdRaset = 0x2B;
constexpr uint8_t kCmdRamwr = 0x2C;
constexpr uint8_t kCmdMadctl = 0x36;
constexpr uint8_t kCmdColmod = 0x3A;
constexpr uint8_t kCmdDisplayInversionOn = 0x21;

Lcd1In28::Lcd1In28(const DevConfigLgpio& dev, LcdScanDir scanDir)
    : dev_(dev), scanDir_(scanDir) {}

void Lcd1In28::reset() const {
    dev_.setRst(true);
    DevConfigLgpio::delayMs(10);
    dev_.setRst(false);
    DevConfigLgpio::delayMs(20);
    dev_.setRst(true);
    DevConfigLgpio::delayMs(120);
}

void Lcd1In28::writeCommand(uint8_t cmd) const {
    dev_.setDc(false);
    dev_.spiWriteByte(cmd);
}

void Lcd1In28::writeDataByte(uint8_t data) const {
    dev_.setDc(true);
    dev_.spiWriteByte(data);
}

void Lcd1In28::writeDataBytes(const uint8_t* data, std::size_t size) const {
    if (size == 0) {
        return;
    }
    dev_.setDc(true);
    dev_.spiWriteBytes(data, size);
}

void Lcd1In28::writeDataBytes(const std::vector<uint8_t>& data) const {
    if (data.empty()) {
        return;
    }
    dev_.setDc(true);
    dev_.spiWriteBytes(data);
}

void Lcd1In28::initReg() const {
    writeCommand(0xEF);

    writeCommand(0xEB);
    writeDataByte(0x14);

    writeCommand(0xFE);
    writeCommand(0xEF);

    writeCommand(0xEB);
    writeDataByte(0x14);

    writeCommand(0x84);
    writeDataByte(0x40);

    writeCommand(0x85);
    writeDataByte(0xFF);

    writeCommand(0x86);
    writeDataByte(0xFF);

    writeCommand(0x87);
    writeDataByte(0xFF);

    writeCommand(0x88);
    writeDataByte(0x0A);

    writeCommand(0x89);
    writeDataByte(0x21);

    writeCommand(0x8A);
    writeDataByte(0x00);

    writeCommand(0x8B);
    writeDataByte(0x80);

    writeCommand(0x8C);
    writeDataByte(0x01);

    writeCommand(0x8D);
    writeDataByte(0x01);

    writeCommand(0x8E);
    writeDataByte(0xFF);

    writeCommand(0x8F);
    writeDataByte(0xFF);

    writeCommand(0xB6);
    writeDataBytes({0x00, 0x20});

    const uint8_t madctl = (scanDir_ == LcdScanDir::Horizontal)
        ? static_cast<uint8_t>(0x00U | 0x08U)
        : static_cast<uint8_t>(0x60U | 0x08U);
    writeCommand(kCmdMadctl);
    writeDataByte(madctl);

    writeCommand(kCmdColmod);
    writeDataByte(0x05);

    writeCommand(0x90);
    writeDataBytes({0x08, 0x08, 0x08, 0x08});

    writeCommand(0xBD);
    writeDataByte(0x06);

    writeCommand(0xBC);
    writeDataByte(0x00);

    writeCommand(0xFF);
    writeDataBytes({0x60, 0x01, 0x04});

    writeCommand(0xC3);
    writeDataByte(0x13);
    writeCommand(0xC4);
    writeDataByte(0x13);

    writeCommand(0xC9);
    writeDataByte(0x22);

    writeCommand(0xBE);
    writeDataByte(0x11);

    writeCommand(0xE1);
    writeDataBytes({0x10, 0x0E});

    writeCommand(0xDF);
    writeDataBytes({0x21, 0x0C, 0x02});

    writeCommand(0xF0);
    writeDataBytes({0x45, 0x09, 0x08, 0x08, 0x26, 0x2A});

    writeCommand(0xF1);
    writeDataBytes({0x43, 0x70, 0x72, 0x36, 0x37, 0x6F});

    writeCommand(0xF2);
    writeDataBytes({0x45, 0x09, 0x08, 0x08, 0x26, 0x2A});

    writeCommand(0xF3);
    writeDataBytes({0x43, 0x70, 0x72, 0x36, 0x37, 0x6F});

    writeCommand(0xED);
    writeDataBytes({0x1B, 0x0B});

    writeCommand(0xAE);
    writeDataByte(0x77);

    writeCommand(0xCD);
    writeDataByte(0x63);

    writeCommand(0x70);
    writeDataBytes({0x07, 0x07, 0x04, 0x0E, 0x0F, 0x09, 0x07, 0x08, 0x03});

    writeCommand(0xE8);
    writeDataByte(0x34);

    writeCommand(0x62);
    writeDataBytes({0x18, 0x0D, 0x71, 0xED, 0x70, 0x70, 0x18, 0x0F, 0x71, 0xEF, 0x70, 0x70});

    writeCommand(0x63);
    writeDataBytes({0x18, 0x11, 0x71, 0xF1, 0x70, 0x70, 0x18, 0x13, 0x71, 0xF3, 0x70, 0x70});

    writeCommand(0x64);
    writeDataBytes({0x28, 0x29, 0xF1, 0x01, 0xF1, 0x00, 0x07});

    writeCommand(0x66);
    writeDataBytes({0x3C, 0x00, 0xCD, 0x67, 0x45, 0x45, 0x10, 0x00, 0x00, 0x00});

    writeCommand(0x67);
    writeDataBytes({0x00, 0x3C, 0x00, 0x00, 0x00, 0x01, 0x54, 0x10, 0x32, 0x98});

    writeCommand(0x74);
    writeDataBytes({0x10, 0x85, 0x80, 0x00, 0x00, 0x4E, 0x00});

    writeCommand(0x98);
    writeDataBytes({0x3E, 0x07});

    writeCommand(0x35); 

    writeCommand(kCmdDisplayInversionOn); 

    writeCommand(kCmdSleepOut);
    DevConfigLgpio::delayMs(120);

    writeCommand(kCmdDisplayOn);
    DevConfigLgpio::delayMs(20);
}

void Lcd1In28::init() {
    reset();
    initReg();
}

void Lcd1In28::setBacklight(bool on) const {
    dev_.setBacklight(on);
}

void Lcd1In28::setWindows(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd) const {
    if (xStart > xEnd || yStart > yEnd || xEnd >= kWidth || yEnd >= kHeight) {
        throw std::out_of_range("Lcd1In28::setWindows: neplatne souradnice okna");
    }

    writeCommand(kCmdCaset);
    writeDataBytes({
        static_cast<uint8_t>((xStart >> 8) & 0xFFU),
        static_cast<uint8_t>(xStart & 0xFFU),
        static_cast<uint8_t>((xEnd >> 8) & 0xFFU),
        static_cast<uint8_t>(xEnd & 0xFFU)
    });

    writeCommand(kCmdRaset);
    writeDataBytes({
        static_cast<uint8_t>((yStart >> 8) & 0xFFU),
        static_cast<uint8_t>(yStart & 0xFFU),
        static_cast<uint8_t>((yEnd >> 8) & 0xFFU),
        static_cast<uint8_t>(yEnd & 0xFFU)
    });

    writeCommand(kCmdRamwr);
}

void Lcd1In28::fillWindow(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd, uint16_t colorRgb565) const {
    setWindows(xStart, yStart, xEnd, yEnd);

    const std::size_t width = static_cast<std::size_t>(xEnd - xStart + 1);
    const std::size_t height = static_cast<std::size_t>(yEnd - yStart + 1);
    const std::size_t pixelCount = width * height;

    const uint8_t hi = static_cast<uint8_t>((colorRgb565 >> 8) & 0xFFU);
    const uint8_t lo = static_cast<uint8_t>(colorRgb565 & 0xFFU);

    std::vector<uint8_t> rowBuf(width * 2);
    for (std::size_t i = 0; i < width; ++i) {
        rowBuf[i * 2] = hi;
        rowBuf[i * 2 + 1] = lo;
    }

    dev_.setDc(true);
    for (std::size_t row = 0; row < height; ++row) {
        dev_.spiWriteBytes(rowBuf);
    }
}

void Lcd1In28::fillScreen(uint16_t colorRgb565) const {
    fillWindow(0, 0, kWidth - 1, kHeight - 1, colorRgb565);
}

void Lcd1In28::displayBuffer(const std::vector<uint16_t>& pixelsRgb565) const {
    const std::size_t expected = static_cast<std::size_t>(kWidth) * static_cast<std::size_t>(kHeight);
    if (pixelsRgb565.size() != expected) {
        throw std::invalid_argument("Lcd1In28::displayBuffer: ocekavan buffer 240x240 pixelu");
    }

    setWindows(0, 0, kWidth - 1, kHeight - 1);

    std::vector<uint8_t> rawBytes(expected * 2);
    for (std::size_t i = 0; i < expected; ++i) {
        const uint16_t px = pixelsRgb565[i];
        rawBytes[i * 2] = static_cast<uint8_t>((px >> 8) & 0xFFU);
        rawBytes[i * 2 + 1] = static_cast<uint8_t>(px & 0xFFU);
    }

    dev_.setDc(true);
    dev_.spiWriteBytes(rawBytes);
}