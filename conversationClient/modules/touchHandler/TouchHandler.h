#pragma once

#include "../i2cBus/I2CBus.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <chrono>
#include <cmath>
#include <stdexcept>
#include <string>
#include <lgpio.h>
enum class TouchEventType {
    None,
    TouchMove,
    Swipe
};

enum class SwipeDirection {
    None,
    Left,
    Right,
    Up,
    Down
};

struct TouchEvent {
    TouchEventType type{TouchEventType::None};
    int x{0};
    int y{0};
    int dx{0};
    int dy{0};
    SwipeDirection swipe{SwipeDirection::None};
};

struct TouchHandlerConfig {
    int gpioChip{0};
    int tpRstPin{6};
    int tpIntPin{16};
    int minSwipePx{35};
    int releaseTimeoutMs{70};
    int pollIntervalMs{8};
    bool emitTouchMove{false};
};

class TouchHandler {
public:
    TouchHandler(std::shared_ptr<I2CBus> i2cBus, const TouchHandlerConfig& cfg = {});
    ~TouchHandler();

    void handleTouch();

    void stop() noexcept;
    [[nodiscard]] std::optional<TouchEvent> getEvent();

private:
    void workerLoop();
    void initController();
    void configurePointMode();
    [[nodiscard]] bool readPoint(int& outX, int& outY);
    void pushEvent(const TouchEvent& ev);
    [[nodiscard]] SwipeDirection classifySwipe(int dx, int dy) const noexcept;

    std::shared_ptr<I2CBus> i2c_;
    TouchHandlerConfig cfg_;

    int chipHandle_{-1};
    bool rstClaimed_{false};
    bool intClaimed_{false};

    std::atomic<bool> running_{false};
    std::thread worker_;

    mutable std::mutex queueMutex_;
    std::queue<TouchEvent> eventQueue_;
};