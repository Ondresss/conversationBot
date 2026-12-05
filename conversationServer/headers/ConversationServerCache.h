#pragma once
#include <string>
#include <atomic>
class ConversationServerCache {
public:
    ConversationServerCache() = default;
    ~ConversationServerCache() = default;

    void setSpeechToTextOutput(const std::shared_ptr<Client>& client, const std::string& output) {
        if (!client) {
            throw std::invalid_argument("ConversationServerCache::setSpeechToTextOutput() Client pointer is null");
        }
        std::lock_guard<std::shared_mutex> lock(mtx);
        cache[client->getId()] = output;
    }
    const std::string& getSpeechToTextOutput(const std::shared_ptr<Client>& client) const {
        std::lock_guard<std::shared_mutex> lock(mtx);
        auto it = cache.find(client->getId());
        if (it != cache.end()) {
            return it->second;
        }
        throw std::runtime_error("ConversationServerCache::getSpeechToTextOutput(): Client not found in cache");
    }
    void switchActiveState(bool state) {
        this->active = state;
    }
    bool isActive() const {
        return active;
    }
private:
    std::unordered_map<std::size_t, std::string> cache;
    mutable std::shared_mutex mtx;
    std::string speechToTextOutput;
    std::atomic<bool> active = false;
};
