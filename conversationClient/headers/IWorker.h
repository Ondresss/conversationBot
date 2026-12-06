#pragma once
#include <atomic>
#include <memory>
#include <thread>
class IWorker {
public:
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void work() = 0;
    virtual ~IWorker() = default;
protected:
    std::atomic<bool> running{false};
    std::unique_ptr<std::thread> workerThread = nullptr;
};