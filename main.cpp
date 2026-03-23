#include "parse/parse.hpp"
#include "cities_codes_cache/cities_codes_cache.hpp"
#include "routes_cache/routes_cache.hpp"
#include "tools/tools.hpp"
#include "error_handlers.hpp"
#include "api_key.hpp"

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

int main(){
    auto yandex_path_res = GetCachePath("cities_code_cache.json");
    if (!yandex_path_res) {
        std::cout << "Ошибка: " << yandex_path_res.error().message_ << std::endl;
        return 1;
    }
    const std::string yandex_codes_path = *yandex_path_res;
    
    auto routes_path_res = GetCachePath("routes_cache.json");
    if (!routes_path_res) {
        std::cout << "Ошибка: " << routes_path_res.error().message_ << std::endl;
        return 1;
    }
    const std::string routes_cache_path = *routes_path_res;

    std::string source;
    std::string dest;
    std::string date;
    std::cout << "Enter - <source> <dest> <yyyy-mm-dd>\n";
    std::cin >> source >> dest >> date;
    
    auto date_validation = ValidateDate(date);
    if (!date_validation) {
        std::cout << "Ошибка: " << date_validation.error().message_ << std::endl;
        return 1;
    }
    
    const std::string key = source + "-" + dest + "-" + date;

    json data;

    std::string source_code;
    std::string dest_code;

    auto source_code_res = GetYandexCode(source, yandex_codes_path);
    if (!source_code_res) {
        std::cout << "Ошибка: " << source_code_res.error().message_ << std::endl;
        return 1;
    }
    source_code = *source_code_res;

    auto dest_code_res = GetYandexCode(dest, yandex_codes_path);
    if (!dest_code_res) {
        std::cout << "Ошибка: " << dest_code_res.error().message_ << std::endl;
        return 1;
    }
    dest_code = *dest_code_res;

    auto cache_res = GetJsonFromCache(routes_cache_path, key);
    if (!cache_res) {
        std::cout << "В кэше нет данных. Идем в API Яндекса...\n";
        
        auto api_res = GetJsonFromApi(routes_cache_path, key, source_code, dest_code, date);
        if (!api_res) {
            std::cout << "Не удалось получить данные: " << api_res.error().message_ << std::endl;
            return 1;
        }
        data = *api_res;
    } else {
        std::cout << "Данные успешно загружены из кэша\n";
        data = *cache_res;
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