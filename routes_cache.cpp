#include "routes_cache.hpp"

void DeleteOldData(json& cache) {
    auto now = std::time(nullptr);
    const int ttl = 24 * 3600;
    
    for (auto it = cache.begin(); it != cache.end(); ) {
        auto& entry = it.value();
        
        if (!entry.contains("timestamp")) {
            it = cache.erase(it);
            continue;
        }
        
        // Пробуем получить как число
        if (!entry["timestamp"].is_number()) {
            it = cache.erase(it);
            continue;
        }
        
        time_t timestamp = entry["timestamp"].get<time_t>();
        
        if (now - timestamp > ttl) {
            it = cache.erase(it);
        } else {
            ++it;
        }
    }
}

void AddJsonToCache(const std::string& routes_cache_path, 
                    const std::string& key, const json& data) {
    json cache;
    std::ifstream cache_file(routes_cache_path);
    if (cache_file.is_open()) {
        try {
            cache = json::parse(cache_file);
        } catch (const json::parse_error&) {
            return;
        }
        cache_file.close();
    } else {
        return;
    }

    DeleteOldData(cache);

    auto now = std::time(nullptr);
    cache[key]["timestamp"] = now;
    cache[key]["data"] = data;
    
    std::ofstream res_file(routes_cache_path);
    if (!res_file.is_open()) {
        return;
    }
    
    res_file << cache.dump(2);
    res_file.close();
}

bool GetJsonFromCache(const std::string& routes_cache_path, 
                      const std::string& key, json& data) {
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

    if (!cache.contains(key)) {
        return false;
    }

    data = cache[key]["data"];
    return true;
}
