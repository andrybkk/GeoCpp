#include "routes_cache.hpp"


bool AddJsonToCache(const std::string& routes_cache_path, const std::string& key, const json& data) {
    json cache;
    std::ifstream cache_file(routes_cache_path);
    if (cache_file.is_open()) {
        try {
            cache = json::parse(cache_file);
        } catch (const json::parse_error& error) {
            return false;
        }
        cache_file.close();
    } else {
        return false;
    }

    auto now = std::time(nullptr);
    cache[key]["timestamp"] = now;
    cache[key]["data"] = data;
    
    std::ofstream res_file(routes_cache_path);
    if (!res_file.is_open()) {
        return false;
    }
    
    res_file << cache.dump(2);
    res_file.close();
    
    return true;
}

bool GetJsonFromCache(const std::string& routes_cache_path, const std::string& key, json& data) {
    json cache;
    std::ifstream cache_file(routes_cache_path);
    if (cache_file.is_open()) {
        try {
            cache = json::parse(cache_file);
        } catch (const json::parse_error&) {
            return false;
        }
        cache_file.close();
    } else {
        return false;
    }

    if (!cache.contains(key) || !cache[key].contains("timestamp")) {
        return false;
    }
    
    auto now = std::time(nullptr);
    int ttl = 3600;
    time_t time_added = cache[key]["timestamp"];
    
    if (now - time_added < ttl) {
        data = cache[key]["data"];
        return true;
    }
    
    return false;
}