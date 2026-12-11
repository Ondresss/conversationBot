#pragma once
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

enum class SignalClient {
    CAMERA,
    CONVERSATION,
    TELEMETRY
};

struct ClientSignal {
    bool active{false};
};

class SignalContext {
public:
    static SignalContext& getInstance() {
        static SignalContext instance;
        return instance;
    }

    void setSignal(SignalClient client, const ClientSignal& signal) {
        std::lock_guard<std::mutex> lock(mutex_);
        signals_[client] = signal;
    }

    std::optional<ClientSignal> getSignal(SignalClient client) const {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto it = signals_.find(client);
        if (it == signals_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

private:
    SignalContext() = default;

    mutable std::mutex mutex_;
    std::unordered_map<SignalClient, ClientSignal> signals_;
};