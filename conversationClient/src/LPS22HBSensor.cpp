#include "../headers/LPS22HBSensor.h"

void LPS22HBSensor::update() {
    auto data = this->calculatePressureData();
    this->telemetryContext->update(data);
    float sleepTime = 1.0f / this->sensorConfig->updateRateHz;
    lguSleep(sleepTime);
}

BarometerData LPS22HBSensor::calculatePressureData() {
    unsigned char u8Buf[3];
    
    if(!LPS22HB_INIT())
    {
        throw std::runtime_error("LPS22HBSensor: Pressure Sensor Error");
    }
    printf("\nPressure Sensor OK\n");
    while(1)
    {
        LPS22HB_START_ONESHOT();        //Trigger one shot data acquisition
        if((I2C_readByte(LPS_STATUS)&0x01)==0x01)   //a new pressure data is generated
        {
            u8Buf[0]=I2C_readByte(LPS_PRESS_OUT_XL);
            u8Buf[1]=I2C_readByte(LPS_PRESS_OUT_L);
            u8Buf[2]=I2C_readByte(LPS_PRESS_OUT_H);
            this->PRESS_DATA=(float)((u8Buf[2]<<16)+(u8Buf[1]<<8)+u8Buf[0])/4096.0f;
        }
        if((I2C_readByte(LPS_STATUS)&0x02)==0x02)   // a new pressure data is generated
        {
            u8Buf[0]=I2C_readByte(LPS_TEMP_OUT_L);
            u8Buf[1]=I2C_readByte(LPS_TEMP_OUT_H);
            this->TEMP_DATA=(float)((u8Buf[1]<<8)+u8Buf[0])/100.0f;
        }
        
    }
    return BarometerData{
        this->PRESS_DATA,
        this->TEMP_DATA
    };
}

