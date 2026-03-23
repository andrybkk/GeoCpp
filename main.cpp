#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"
#include "routes_cache.hpp"
#include "error_handlers.hpp"

std::expected<json, Error> GetJsonFromApi(const std::string& routes_cache_path, const std::string& key, 
                                          const std::string& source_code, const std::string& dest_code, 
                                          const std::string& date) {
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

    if (r.status_code != 200) {
        return std::unexpected(Error(ErrorCode::HttpError, "Ошибка HTTP: " + r.text));
    }

    try {
        json data = json::parse(r.text);
        AddJsonToCache(routes_cache_path, key, data); 
        return data;
    } catch (const json::parse_error& e) {
        return std::unexpected(Error(ErrorCode::Unknown, "Ошибка парсинга JSON от API"));
    }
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


    auto source_code_res = GetYandexCode(source, yandex_codes_path);
    if (!source_code_res) {
        std::cout << "Ошибка: " << source_code_res.error().message_ << std::endl;
        return 1;
    }
    std::string source_code = *source_code_res;

    auto dest_code_res = GetYandexCode(dest, yandex_codes_path);
    if (!dest_code_res) {
        std::cout << "Ошибка: " << dest_code_res.error().message_ << std::endl;
        return 1;
    }
    std::string dest_code = *dest_code_res;

    json data;

    if (!GetJsonFromCache(routes_cache_path, key, data)) {
        std::cout << "В кэше нет данных. Идем в API Яндекса...\n";
        
        auto api_res = GetJsonFromApi(routes_cache_path, key, source_code, dest_code, date);
        if (!api_res) {
            std::cout << "Не удалось получить данные: " << api_res.error().message_ << std::endl;
            return 1;
        }
        data = *api_res;
    } else {
        std::cout << "Данные успешно загружены из кэша!\n";
    }

    std::vector<Graph> routes;

    if (data.contains("segments")) {
        for (auto& segment : data["segments"]) {
            std::optional<Graph> graph;
            
            if (segment.contains("details") && segment["details"].is_array()) {
                graph = ParseTransferGraph(segment);
            } 
            else if (segment.contains("from") && segment.contains("to")) {
                graph = ParseDirectGraph(segment);
            }
            if (graph) {
                routes.push_back(*graph);
            }
        }
    }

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

    return 0;
}