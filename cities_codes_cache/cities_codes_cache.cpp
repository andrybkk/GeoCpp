#include "cities_codes_cache/cities_codes_cache.hpp"

std::expected<void, Error> UpdateYandexCodes(const std::string& yandex_codes_path) {
    cpr::Response r = cpr::Get(
        cpr::Url{"https://api.rasp.yandex.net/v3.0/stations_list/"},
        cpr::Parameters{{"apikey", API_KEY}}
    );
    if (r.status_code != 200) {
        return std::unexpected(Error::http_error("HTTP error: " + std::to_string(r.status_code)));
    }

    std::ofstream file(yandex_codes_path);
    if (!file.is_open()) {
        return std::unexpected(Error::cache_error(yandex_codes_path));
    }
    file << r.text;
    file.close();
    return {};
}

std::expected<void, Error> MakeActualYandexCodes(const std::string& yandex_codes_path) {
    bool need_update = false;
    if (!fs::exists(yandex_codes_path)) {
        need_update = true;
    } else {
        auto last_write = fs::last_write_time(yandex_codes_path);
        auto now = fs::file_time_type::clock::now();
        if ((now - last_write) > std::chrono::hours(24 * 7)) {
            need_update = true;
        }
    }

    if (need_update) {
        return UpdateYandexCodes(yandex_codes_path);
    }
    return{};
}

std::expected<std::string, Error> GetYandexCode(const std::string& city_name, const std::string& yandex_codes_path) {
    auto update_res = MakeActualYandexCodes(yandex_codes_path);
    if (!update_res) {
        return std::unexpected(update_res.error());
    }

    std::ifstream file(yandex_codes_path);
    if (!file.is_open()) {
        return std::unexpected(Error::cache_error(yandex_codes_path));
    }

    json data;
    try {
        file >> data;
    } catch (const json::parse_error& e) {
        return std::unexpected(Error::cache_error(std::string( e.what() ) ));
    }

    for (auto& country : data["countries"]) {
        for (auto& region : country["regions"]) {
            for (auto& settlement : region["settlements"]) {
                if (settlement["title"] == city_name) {
                    return settlement["codes"]["yandex_code"].get<std::string>();
                }
            }
        }
    }
    return std::unexpected(Error::city_not_found(city_name));
}