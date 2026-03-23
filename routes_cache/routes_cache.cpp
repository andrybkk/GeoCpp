#include "routes_cache/routes_cache.hpp"

void DeleteOldData(json& cache) {
    auto now = std::time(nullptr);
    const int ttl = 24 * 3600;
    
    for (auto it = cache.begin(); it != cache.end(); ) {
        auto& entry = it.value();
        
        if (!entry.contains("timestamp")) {
            it = cache.erase(it);
            continue;
        }
        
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

void CheckCacheSize(json& cache, size_t max_size = 100) {
    while (cache.size() > max_size) {
        cache.erase(cache.begin());
    }
}

std::expected<void, Error> AddJsonToCache(const std::string& routes_cache_path,
                                          const std::string& key, const json& data) {
    json cache;
    std::ifstream cache_file(routes_cache_path);
    if (cache_file.is_open()) {
        try {
            cache = json::parse(cache_file);
        } catch (const json::parse_error&) {
        }
        cache_file.close();
    }

    DeleteOldData(cache);
    CheckCacheSize(cache);

    auto now = std::time(nullptr);
    cache[key]["timestamp"] = now;
    cache[key]["data"] = data;

    std::ofstream out_file(routes_cache_path);
    if (!out_file.is_open()) {
        return std::unexpected(Error::cache_error("Не удалось записать файл кэша: " + routes_cache_path));
    }
    out_file << cache.dump(2);
    out_file.close();
    return {};
}

std::expected<json, Error> GetJsonFromCache(const std::string& routes_cache_path,
                                            const std::string& key) {
    std::ifstream cache_file(routes_cache_path);
    if (!cache_file.is_open()) {
        return std::unexpected(Error::cache_error("Не удалось открыть файл кэша: " + routes_cache_path));
    }

    json cache;
    try {
        cache = json::parse(cache_file);
    } catch (const json::parse_error& e) {
        return std::unexpected(Error::cache_error("Неверный JSON в кэше: " + std::string(e.what())));
    }

    if (!cache.contains(key)) {
        return std::unexpected(Error::cache_error("Ключ не найден в кэше: " + key));
    }

    return cache[key]["data"];
}