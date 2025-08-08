#pragma once
#ifndef CACHE_H
#define CACHE_H

#include <string>
#include <list>
#include <unordered_map>
#include <mutex>
#include <optional>

class Cache {
public:
    Cache(size_t max_size);

    std::optional<std::string> get(const std::string& key);
    void put(const std::string& key, const std::string& value);

private:
    size_t max_size_;
    std::list<std::pair<std::string, std::string>> list_;
    std::unordered_map<std::string, decltype(list_.begin())> map_;
    std::mutex mutex_;
};

#endif // CACHE_H