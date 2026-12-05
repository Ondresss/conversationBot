#pragma once
#include "ISensor.h"
#include "TelemetryContext.h"
#include "SensorConfig.h"
#include <memory>
#include "TelemetryData.h"
#include "periphery/LPS22HB.h"
class LPS22HBSensor : public ISensor {
public:
    void update() override;
    LPS22HBSensor(std::shared_ptr<TelemetryContext> telemetryContext,std::shared_ptr<LPS22HBSensorConfig> config) : telemetryContext(telemetryContext),sensorConfig(config) {
        if(!telemetryContext) throw std::runtime_error("LPS22HBSensor: Cannot continue because context wasnt initialized");
        if(!config) throw std::runtime_error("LPS22HBSensor: Cannot continue because config wasnt initialized");
    }
    BarometerData calculatePressureData();
private:
    float PRESS_DATA=0;
    float TEMP_DATA=0;
    std::shared_ptr<TelemetryContext> telemetryContext = nullptr;
    std::shared_ptr<LPS22HBSensorConfig> sensorConfig = nullptr;
};
