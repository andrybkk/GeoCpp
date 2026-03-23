#include "tools/tools.hpp"
#include <iostream>
#include <chrono>
#include <sstream>

std::expected<std::string, Error> GetCachePath(const std::string& cache_file) {
    fs::path current = fs::current_path();
    if (current.filename() == "build") {
        current = current.parent_path();
    }
    fs::path cache_dir = current / "Cache";

    std::error_code ec;
    fs::create_directories(cache_dir, ec);
    if (ec) {
        return std::unexpected(Error::cache_error("Не удалось создать директорию кэша: " + ec.message()));
    }
    return (cache_dir / cache_file).string();
}

std::string TrimTime(const std::string& iso_time) {
    if (iso_time.length() >= 16) {
        return iso_time.substr(11, 5);
    }
    return iso_time;
}

std::expected<void, Error> ValidateDate(const std::string& date) {
    using namespace std::chrono;
    
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return std::unexpected(Error::date_not_found(date + " (неверный формат, нужно YYYY-MM-DD)"));
    }
    
    int y, m, d;
    char dash1, dash2;
    std::istringstream iss(date);
    iss >> y >> dash1 >> m >> dash2 >> d;
    
    if (iss.fail() || dash1 != '-' || dash2 != '-') {
        return std::unexpected(Error::date_not_found(date + " (неверный формат)"));
    }
    
    try {
        year_month_day ymd{year(y), month(m), day(d)};
        if (!ymd.ok()) {
            return std::unexpected(Error::date_not_found(date + " (несуществующая дата)"));
        }
        return {};
    } catch (const std::exception& e) {
        return std::unexpected(Error::date_not_found(date + " (" + e.what() + ")"));
    }
}