#include "Cache.h"

Cache::Cache(size_t max_size) : max_size_(max_size) {}

std::optional<std::string> Cache::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = map_.find(key);

    if (it == map_.end()) {
        return std::nullopt;
    }

    // Move the accessed element to the front of the list (most recently used)
    list_.splice(list_.begin(), list_, it->second);
    return it->second->second;
}

void Cache::put(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = map_.find(key);

    // If the key already exists, update its value and move it to the front
    if (it != map_.end()) {
        it->second->second = value;
        list_.splice(list_.begin(), list_, it->second);
        return;
    }

    // If the cache is full, remove the least recently used item
    if (map_.size() == max_size_) {
        auto last = list_.end();
        --last;
        map_.erase(last->first);
        list_.pop_back();
    }

    // Add the new item to the front
    list_.emplace_front(key, value);
    map_[key] = list_.begin();
}