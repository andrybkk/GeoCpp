#include "tools.hpp"

const std::string GetCachePath(std::string cache_file) {
    fs::path current = fs::current_path();
    if (current.filename() == "build") {
        current = current.parent_path();
    }
    fs::path cache_dir = current / "Cache";
    fs::create_directories(cache_dir);
    return (cache_dir / cache_file ).string();
}

std::string TrimTime(const std::string& iso_time) {
    if (iso_time.length() >= 16) {
        return iso_time.substr(11, 5);
    }
    return iso_time;
}