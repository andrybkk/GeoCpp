#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"
#include "routes_cache.hpp"
#include "error_handlers.hpp"

void PrintRoutes(std::vector<Graph>& routes){
    for (size_t i = 0; i < routes.size(); ++i) {
        std::cout << "\n=== МАРШРУТ " << i+1 << " ===\n";
        for (size_t j = 0; j < routes[i].graph.size(); ++j) {
            std::cout << "  Сегмент " << j+1 << ": " 
                    << routes[i].graph[j].source.title << " -> " 
                    << routes[i].graph[j].dest.title << "\n";
            std::cout << "    Отпр: " << TrimTime(routes[i].graph[j].departure) << "\n";
            std::cout << "    Приб: " << TrimTime(routes[i].graph[j].arrival) << "\n";
        }
    }
}

bool GetSourceDest(std::string& source, std::string dest, 
                   const std::string& yandex_codes_path, std::string& source_code, 
                   std::string& dest_code){

    auto source_code_res = GetYandexCode(source, yandex_codes_path);
    if (!source_code_res) {
        std::cout << "Ошибка: " << source_code_res.error().message_ << std::endl;
        return false;
    }
    source_code = *source_code_res;

    auto dest_code_res = GetYandexCode(dest, yandex_codes_path);
    if (!dest_code_res) {
        std::cout << "Ошибка: " << dest_code_res.error().message_ << std::endl;
        return false;
    }
    dest_code = *dest_code_res;
    return true;
}


int main(){
    const std::string yandex_codes_path = GetCachePath("cities_code_cache.json");
    const std::string routes_cache_path = GetCachePath("routes_cache.json");

    std::string source;
    std::string dest;
    std::string date;
    std::cout << "Enter - <source> <dest> <yyyy-mm-dd>\n";
    std::cin >> source >> dest >> date;
    const std::string key = source + "-" + dest + "-" + date;

    json data;

    std::string source_code;
    std::string dest_code;

    if (!GetSourceDest(source, dest, yandex_codes_path, source_code, dest_code)) return 1;


    if (!GetJsonFromCache(routes_cache_path, key, data)) {
        std::cout << "В кэше нет данных. Идем в API Яндекса...\n";
        
        auto api_res = GetJsonFromApi(routes_cache_path, key, source_code, dest_code, date);
        if (!api_res) {
            std::cout << "Не удалось получить данные: " << api_res.error().message_ << std::endl;
            return 1;
        }
        data = *api_res;
    } else {
        std::cout << "Данные успешно загружены из кэша\n";
    }

    std::vector<Graph> routes;
    ParseRoutesFromJson(routes, data);


    if (routes.size() == 0){
        std::cout << "Маршрута на эту дату не нашлось";
    } else{
        PrintRoutes(routes);
    }


    return 0;
}