#include "../headers/IMUSensor.h"

OrientationData IMUSensor::calculateOrientationAngles() {    
    ImuAngles stAngles = this->imu->read().angles; 

    return OrientationData{
        stAngles.roll,
        stAngles.pitch,
        stAngles.yaw
    };
}

void IMUSensor::update() {
    auto data = this->calculateOrientationAngles();
    this->telemetryContext->update(data);
    float sleepTime = 1.0f / this->sensorConfig->updateRateHz;
    std::this_thread::sleep_for(std::chrono::duration<float>(sleepTime));
}
