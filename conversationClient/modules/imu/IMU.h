#pragma once

#include "../ak09918/AK09918.h"
#include "../qmi8658/QMI8658.h"
#include <memory>

struct ImuAngles {
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;
};

struct ImuSample {
    ImuAngles angles;
    Vec3i16 gyroRaw;
    Vec3i16 accelRaw;
    Vec3i16 magRaw;
    float temperature = 0.0f;
    bool magValid = false;
};

class IMU {
public:
    IMU(std::shared_ptr<I2CBus> qmiBus, std::shared_ptr<I2CBus> magBus);

    bool init(uint8_t magMode = AK09918::CONTINUOUS_20HZ);
    ImuSample read(float dtSeconds = 0.048f);

private:
    void ahrsUpdate(float gx, float gy, float gz,
                    float ax, float ay, float az,
                    float mx, float my, float mz,
                    float halfT);

    QMI8658 qmi_;
    AK09918 mag_;

    Vec3i16 lastValidMag_{0, 0, 0};
    bool hasValidMag_ = false;

    float q0_ = 1.0f;
    float q1_ = 0.0f;
    float q2_ = 0.0f;
    float q3_ = 0.0f;
    float exInt_ = 0.0f;
    float eyInt_ = 0.0f;
    float ezInt_ = 0.0f;
};