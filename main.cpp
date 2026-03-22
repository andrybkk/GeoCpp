#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"

int main(){
    const std::string yandex_codes_path = GetCachePath("cities_code_cache.json");
    const std::string routes_cache_path = GetCachePath("routes_cache.json");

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

    json cache;
    std::string key = source + dest + date;

    cache[key]["timestamp"] = "2026-04-16T15:30:00";
    cache[key]["data"] = data; 

    std::ofstream file(routes_cache_path);
    file << cache.dump(2);
    file.close();


    std::vector<Graph> graphs;

    for (auto& segment : data["segments"]) {
        std::optional<Graph> graph;
        
        if (segment.contains("details") && segment["details"].is_array()) {
            graph = ParseTransferGraph(segment);
        } 
        else if (segment.contains("from") && segment.contains("to")) {
            graph = ParseDirectGraph(segment);
        }
        if (graph) {
            graphs.push_back(*graph);
        }
    }

    for (size_t i = 0; i < graphs.size(); ++i) {
        std::cout << "\n=== МАРШРУТ " << i+1 << " ===\n";
        for (size_t j = 0; j < graphs[i].graph.size(); ++j) {
            std::cout << "  Сегмент " << j+1 << ": " 
                    << graphs[i].graph[j].source.title << " -> " 
                    << graphs[i].graph[j].dest.title << "\n";
            std::cout << "    Отпр: " << TrimTime(graphs[i].graph[j].departure) << "\n";
            std::cout << "    Приб: " << TrimTime(graphs[i].graph[j].arrival) << "\n";
        }
    }

}