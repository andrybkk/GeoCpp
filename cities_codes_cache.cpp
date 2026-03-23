#include "cities_codes_cache.hpp"

void UpdateYandexCodes(std::string yandex_codes_path){
    cpr::Response stations = cpr::Get(
        cpr::Url{"https://api.rasp.yandex.net/v3.0/stations_list/"},
        cpr::Parameters{
            {"apikey", API_KEY},
        }
    );
    json stations_data = json::parse(stations.text);
    std::ofstream file(yandex_codes_path);
    file << stations.text;
    file.close();

}

void MakeActualYandexCodes(const std::string yandex_codes_path){
    bool need_update = false;
    if (!fs::exists(yandex_codes_path)) {
        need_update = true;
    } else {
        auto last_write = fs::last_write_time(yandex_codes_path);
        auto now = fs::file_time_type::clock::now();
        if ((now - last_write) > std::chrono::hours(24)) {
            need_update = true;
        }
    }

    if (need_update) {
        UpdateYandexCodes(yandex_codes_path);
    }
}

std::expected<std::string, Error> GetYandexCode(std::string city_name, const std::string yandex_codes_path){
    MakeActualYandexCodes(yandex_codes_path);
    std::ifstream file(yandex_codes_path);
    if (!file.is_open()) {
        return std::unexpected(Error(ErrorCode::CacheError, "Не удалось открыть кэш кодов городов"));
    }
    
    json data;
    file >> data;
    file.close();
    
    for (auto& country : data["countries"]){
        for (auto& region : country["regions"]){
            for (auto& settlement : region["settlements"]){
                if (settlement["title"] == city_name){
                    return settlement["codes"]["yandex_code"];
                }
            }
        }
    }
    return std::unexpected(Error::city_not_found("Не найден город: " + city_name));
}