#pragma once
#include "../modules/i2cBus/I2CBus.h"


class ISensor {
public:
    ISensor() {}
    virtual ~ISensor() = default;
    virtual void update() = 0;
};