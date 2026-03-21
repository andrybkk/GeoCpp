#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"

#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"

int main(){
    const std::string yandex_codes_path = GetCachePath("cities_code_cache.json");

    std::string source;
    std::string dest;
    std::string date;
    std::cout << "--source --dest --yyyy-mm-dd\n";
    std::cin >> source >> dest >> date;
    std::string source_code = GetYandexCode(source, yandex_codes_path);
    std::string dest_code = GetYandexCode(dest, yandex_codes_path);

    cpr::Response r = cpr::Get(
        cpr::Url{"https://api.rasp.yandex.net/v3.0/search/"},
        cpr::Parameters{
            {"apikey", API_KEY},
            {"from", source_code},
            {"to", dest_code},
            {"date", date}, 
            {"transfers", "true"}
        }
    );

    std::cout << "HTTP статус: " << r.status_code << std::endl;
    if (r.status_code != 200) {
        std::cout << "Ошибка: " << r.text << std::endl;
        return 1;
    }

    json data = json::parse(r.text);


    for (auto& segment : data["segments"]) {

        std::string from_station = segment["departure_from"]["title"];
        std::string to_station = segment["arrival_to"]["title"];
        std::string departure_time = segment["departure"];
        std::string arrival_time = segment["arrival"];
        
        std::cout << "Отправление: " << from_station << " в " << TrimTime(departure_time) << "\n";
        std::cout << "Прибытие: " << to_station << " в " << TrimTime(arrival_time) << "\n";
        
    }

}