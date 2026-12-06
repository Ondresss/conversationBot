#include "DevConfigLgpio.h"


void checkLg(int rc, const char* func) {
    if (rc < 0) {
        throw std::runtime_error(
            std::string(func) + " failed: " + std::to_string(rc) + " (" + lguErrorText(rc) + ")"
        );
    }
}

void DevConfigLgpio::claimOutputPin(int& pinVar, int bcmPin, int initialValue) {
    if (bcmPin < 0) {
        pinVar = -1;
        return;
    }
    int rc = lgGpioClaimOutput(chipHandle_, 0, bcmPin, initialValue);
    checkLg(rc, "lgGpioClaimOutput");
    pinVar = bcmPin;
}

DevConfigLgpio::DevConfigLgpio(const DisplaySpiConfig& spiCfg, const DisplayPinConfig& pinCfg) {
    try {
        int hSpi = lgSpiOpen(spiCfg.device, spiCfg.channel, spiCfg.speedHz, spiCfg.flags);
        checkLg(hSpi, "lgSpiOpen");
        spiHandle_ = hSpi;

        int hChip = lgGpiochipOpen(pinCfg.gpioChip);
        checkLg(hChip, "lgGpiochipOpen");
        chipHandle_ = hChip;

        claimOutputPin(dcPin_, pinCfg.dcPin, 0);
        claimOutputPin(rstPin_, pinCfg.rstPin, 1);
        claimOutputPin(blPin_, pinCfg.blPin, 0);
    } catch (...) {
        cleanup();
        throw;
    }
}

void DevConfigLgpio::cleanup() noexcept {
    if (chipHandle_ >= 0) {
        if (dcPin_ >= 0) lgGpioFree(chipHandle_, dcPin_);
        if (rstPin_ >= 0) lgGpioFree(chipHandle_, rstPin_);
        if (blPin_ >= 0) lgGpioFree(chipHandle_, blPin_);
        lgGpiochipClose(chipHandle_);
        chipHandle_ = -1;
    }
    dcPin_ = -1;
    rstPin_ = -1;
    blPin_ = -1;

    if (spiHandle_ >= 0) {
        lgSpiClose(spiHandle_);
        spiHandle_ = -1;
    }
}

DevConfigLgpio::~DevConfigLgpio() {
    cleanup();
}

DevConfigLgpio::DevConfigLgpio(DevConfigLgpio&& other) noexcept
    : spiHandle_(other.spiHandle_),
      chipHandle_(other.chipHandle_),
      dcPin_(other.dcPin_),
      rstPin_(other.rstPin_),
      blPin_(other.blPin_) {
    other.spiHandle_ = -1;
    other.chipHandle_ = -1;
    other.dcPin_ = -1;
    other.rstPin_ = -1;
    other.blPin_ = -1;
}

DevConfigLgpio& DevConfigLgpio::operator=(DevConfigLgpio&& other) noexcept {
    if (this != &other) {
        cleanup();
        spiHandle_ = other.spiHandle_;
        chipHandle_ = other.chipHandle_;
        dcPin_ = other.dcPin_;
        rstPin_ = other.rstPin_;
        blPin_ = other.blPin_;

        other.spiHandle_ = -1;
        other.chipHandle_ = -1;
        other.dcPin_ = -1;
        other.rstPin_ = -1;
        other.blPin_ = -1;
    }
    return *this;
}

void DevConfigLgpio::spiWriteByte(uint8_t value) const {
    spiWriteBytes(&value, 1);
}

void DevConfigLgpio::spiWriteBytes(const uint8_t* data, std::size_t size) const {
    if (!data || size == 0) return;

    constexpr std::size_t kMaxChunk = 4096;
    std::size_t offset = 0;
    while (offset < size) {
        int n = static_cast<int>(std::min(kMaxChunk, size - offset));
        int rc = lgSpiWrite(spiHandle_, reinterpret_cast<const char*>(data + offset), n);
        checkLg(rc, "lgSpiWrite");
        offset += static_cast<std::size_t>(n);
    }
}

void DevConfigLgpio::spiWriteBytes(const std::vector<uint8_t>& data) const {
    spiWriteBytes(data.data(), data.size());
}

void DevConfigLgpio::setDc(bool high) const {
    if (dcPin_ < 0) return;
    int rc = lgGpioWrite(chipHandle_, dcPin_, high ? 1 : 0);
    checkLg(rc, "lgGpioWrite(DC)");
}

void DevConfigLgpio::setRst(bool high) const {
    if (rstPin_ < 0) return;
    int rc = lgGpioWrite(chipHandle_, rstPin_, high ? 1 : 0);
    checkLg(rc, "lgGpioWrite(RST)");
}

void DevConfigLgpio::setBacklight(bool on) const {
    if (blPin_ < 0) return;
    int rc = lgGpioWrite(chipHandle_, blPin_, on ? 1 : 0);
    checkLg(rc, "lgGpioWrite(BL)");
}

void DevConfigLgpio::delayMs(unsigned int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}