#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include <lgpio.h>
#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <string>
#include <thread>
struct DisplayPinConfig {
    int gpioChip{0};
    int dcPin{24};
    int rstPin{27};
    int blPin{23}; 
};

struct DisplaySpiConfig {
    int device{0};
    int channel{0};
    int speedHz{20000000};
    int flags{0};
};

class DevConfigLgpio {
public:
    DevConfigLgpio(const DisplaySpiConfig& spiCfg, const DisplayPinConfig& pinCfg);
    ~DevConfigLgpio();

    DevConfigLgpio(const DevConfigLgpio&) = delete;
    DevConfigLgpio& operator=(const DevConfigLgpio&) = delete;
    DevConfigLgpio(DevConfigLgpio&& other) noexcept;
    DevConfigLgpio& operator=(DevConfigLgpio&& other) noexcept;

    void spiWriteByte(uint8_t value) const;
    void spiWriteBytes(const uint8_t* data, std::size_t size) const;
    void spiWriteBytes(const std::vector<uint8_t>& data) const;

    void setDc(bool high) const;
    void setRst(bool high) const;
    void setBacklight(bool on) const;

    static void delayMs(unsigned int ms);

private:
    void cleanup() noexcept;
    void claimOutputPin(int& pinVar, int bcmPin, int initialValue);

    int spiHandle_{-1};
    int chipHandle_{-1};
    int dcPin_{-1};
    int rstPin_{-1};
    int blPin_{-1};
};