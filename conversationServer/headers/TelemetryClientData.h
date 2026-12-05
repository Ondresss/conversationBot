#pragma once
#include "TelemetryData.h"
#include <string>
#include <chrono>
#include <sstream>

struct TelemetryClientData {
    std::string timeStamp;
    TelemetryData telemetryData;

    explicit TelemetryClientData(const TelemetryData& data) : telemetryData(data) {
        const std::time_t timestamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::string raw = std::ctime(&timestamp) ? std::string(std::ctime(&timestamp)) : std::string{};
        if (!raw.empty() && raw.back() == '\n') {
            raw.pop_back();
        }
        this->timeStamp = std::move(raw);
    }

    std::string toString() const {
        const auto& ori = this->telemetryData.orientationData;
        std::stringstream ss;
        ss << "Orientation data: [roll: " << ori.roll
           << ", pitch: " << ori.pitch
           << ", yaw: " << ori.yaw << "]";
        return ss.str();
    }
};