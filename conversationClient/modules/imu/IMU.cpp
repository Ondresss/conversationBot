#include "IMU.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr float kKp = 4.50f;
constexpr float kKi = 1.0f;
constexpr float kDegToRad = 0.0175f;      
constexpr float kRadToDeg = 57.3f;         
constexpr float kGyroScale32Dps = 32.0f;  

float invSqrtSafe(float x) {
    return (x > 1e-12f) ? (1.0f / std::sqrt(x)) : 0.0f;
}
} 

IMU::IMU(std::shared_ptr<I2CBus> qmiBus, std::shared_ptr<I2CBus> magBus)
    : qmi_(std::move(qmiBus)), mag_(std::move(magBus)) {}

bool IMU::init(uint8_t magMode) {
    if (!qmi_.init()) {
        return false;
    }
    if (!mag_.init(magMode)) {
        return false;
    }

    q0_ = 1.0f;
    q1_ = 0.0f;
    q2_ = 0.0f;
    q3_ = 0.0f;
    exInt_ = 0.0f;
    eyInt_ = 0.0f;
    ezInt_ = 0.0f;
    lastValidMag_ = {0, 0, 0};
    hasValidMag_ = false;
    return true;
}

ImuSample IMU::read(float dtSeconds) {
    ImuSample sample{};

    if (!qmi_.readAccel(sample.accelRaw) || !qmi_.readGyro(sample.gyroRaw)) {
        sample.angles.roll  = std::atan2(2.0f * q2_ * q3_ + 2.0f * q0_ * q1_,
                                         -2.0f * q1_ * q1_ - 2.0f * q2_ * q2_ + 1.0f) * kRadToDeg;
        float sinPitch = std::clamp(-2.0f * q1_ * q3_ + 2.0f * q0_ * q2_, -1.0f, 1.0f);
        sample.angles.pitch = std::asin(sinPitch) * kRadToDeg;
        sample.angles.yaw   = std::atan2(-2.0f * q1_ * q2_ - 2.0f * q0_ * q3_,
                                         2.0f * q2_ * q2_ + 2.0f * q3_ * q3_ - 1.0f) * kRadToDeg;
        return sample;
    }

    sample.magValid = mag_.readData(sample.magRaw);
    if (sample.magValid) {
        lastValidMag_ = sample.magRaw;
        hasValidMag_ = true;
    } else if (hasValidMag_) {
        sample.magRaw = lastValidMag_;
    }

    sample.temperature = qmi_.readTemp();

    const float gx = (static_cast<float>(sample.gyroRaw.x) / kGyroScale32Dps) * kDegToRad;
    const float gy = (static_cast<float>(sample.gyroRaw.y) / kGyroScale32Dps) * kDegToRad;
    const float gz = (static_cast<float>(sample.gyroRaw.z) / kGyroScale32Dps) * kDegToRad;

    const float clampedDt = std::clamp(dtSeconds, 0.001f, 0.5f);
    ahrsUpdate(
        gx, gy, gz,
        static_cast<float>(sample.accelRaw.x),
        static_cast<float>(sample.accelRaw.y),
        static_cast<float>(sample.accelRaw.z),
        static_cast<float>(sample.magRaw.x),
        static_cast<float>(sample.magRaw.y),
        static_cast<float>(sample.magRaw.z),
        0.5f * clampedDt
    );

    const float sinPitch = std::clamp(-2.0f * q1_ * q3_ + 2.0f * q0_ * q2_, -1.0f, 1.0f);
    sample.angles.pitch = std::asin(sinPitch) * kRadToDeg;
    sample.angles.roll  = std::atan2(2.0f * q2_ * q3_ + 2.0f * q0_ * q1_,
                                     -2.0f * q1_ * q1_ - 2.0f * q2_ * q2_ + 1.0f) * kRadToDeg;
    sample.angles.yaw   = std::atan2(-2.0f * q1_ * q2_ - 2.0f * q0_ * q3_,
                                     2.0f * q2_ * q2_ + 2.0f * q3_ * q3_ - 1.0f) * kRadToDeg;
    return sample;
}

void IMU::ahrsUpdate(float gx, float gy, float gz,
                     float ax, float ay, float az,
                     float mx, float my, float mz,
                     float halfT) {
    const float q0q0 = q0_ * q0_, q0q1 = q0_ * q1_, q0q2 = q0_ * q2_, q0q3 = q0_ * q3_;
    const float q1q1 = q1_ * q1_, q1q2 = q1_ * q2_, q1q3 = q1_ * q3_;
    const float q2q2 = q2_ * q2_, q2q3 = q2_ * q3_, q3q3 = q3_ * q3_;

    float norm = invSqrtSafe(ax * ax + ay * ay + az * az);
    ax *= norm; ay *= norm; az *= norm;

    norm = invSqrtSafe(mx * mx + my * my + mz * mz);
    mx *= norm; my *= norm; mz *= norm;

    const float hx = 2.0f * mx * (0.5f - q2q2 - q3q3) + 2.0f * my * (q1q2 - q0q3) + 2.0f * mz * (q1q3 + q0q2);
    const float hy = 2.0f * mx * (q1q2 + q0q3) + 2.0f * my * (0.5f - q1q1 - q3q3) + 2.0f * mz * (q2q3 - q0q1);
    const float hz = 2.0f * mx * (q1q3 - q0q2) + 2.0f * my * (q2q3 + q0q1) + 2.0f * mz * (0.5f - q1q1 - q2q2);
    const float bx = std::sqrt(hx * hx + hy * hy);
    const float bz = hz;

    const float vx = 2.0f * (q1q3 - q0q2);
    const float vy = 2.0f * (q0q1 + q2q3);
    const float vz = q0q0 - q1q1 - q2q2 + q3q3;
    const float wx = 2.0f * bx * (0.5f - q2q2 - q3q3) + 2.0f * bz * (q1q3 - q0q2);
    const float wy = 2.0f * bx * (q1q2 - q0q3) + 2.0f * bz * (q0q1 + q2q3);
    const float wz = 2.0f * bx * (q0q2 + q1q3) + 2.0f * bz * (0.5f - q1q1 - q2q2);

    const float ex = (ay * vz - az * vy) + (my * wz - mz * wy);
    const float ey = (az * vx - ax * vz) + (mz * wx - mx * wz);
    const float ez = (ax * vy - ay * vx) + (mx * wy - my * wx);

    if (ex != 0.0f && ey != 0.0f && ez != 0.0f) {
        exInt_ += ex * kKi * halfT;
        eyInt_ += ey * kKi * halfT;
        ezInt_ += ez * kKi * halfT;

        gx += kKp * ex + exInt_;
        gy += kKp * ey + eyInt_;
        gz += kKp * ez + ezInt_;
    }

    q0_ += (-q1_ * gx - q2_ * gy - q3_ * gz) * halfT;
    q1_ += ( q0_ * gx + q2_ * gz - q3_ * gy) * halfT;
    q2_ += ( q0_ * gy - q1_ * gz + q3_ * gx) * halfT;
    q3_ += ( q0_ * gz + q1_ * gy - q2_ * gx) * halfT;

    norm = invSqrtSafe(q0_ * q0_ + q1_ * q1_ + q2_ * q2_ + q3_ * q3_);
    q0_ *= norm; q1_ *= norm; q2_ *= norm; q3_ *= norm;
}