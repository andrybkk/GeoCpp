#include "parse/parse.hpp"
#include "tools/tools.hpp"
#include "routes_cache/routes_cache.hpp"
#include "api_key.hpp"
#include <cpr/cpr.h>

#ifdef TEST_MODE
#include "../tests/mocks/mock_http_client.hpp"
#define HTTP_GET MockGet
#else
#define HTTP_GET cpr::Get
#endif

template<typename T>
std::optional<T> OptGet(const json& data, const std::string& name) {
    if (data.contains(name) && !data[name].is_null()) {
        return data[name].get<T>();
    }
    return std::nullopt;
}

template<typename T>
std::expected<T, Error> ExpGet(const json& data, const std::string& name) {
    auto res = OptGet<T>(data, name);
    if (res) {
        return *res;
    }
    return std::unexpected(Error::unknown("Отсутствует поле: " + name));
}

std::string ExtractApiErrorMessage(const json& error_data) {
    if (error_data.contains("text")) {
        return error_data["text"].get<std::string>();
    }
    return "Ошибка API";
}

std::optional<Edge> ParseEdge(json data) {
    Edge edge;

    auto arrival = ExpGet<std::string>(data, "arrival");
    if (!arrival) return std::nullopt;
    edge.arrival = *arrival;

    auto departure = ExpGet<std::string>(data, "departure");
    if (!departure) return std::nullopt;
    edge.departure = *departure;

    auto start_date = ExpGet<std::string>(data, "start_date");
    if (!start_date) return std::nullopt;
    edge.start_date = *start_date;

    edge.duration = OptGet<int>(data, "duration").value_or(0);
    
    edge.source.title = OptGet<std::string>(data["from"], "title").value_or("");
    edge.source.station_type = OptGet<std::string>(data["from"], "station_type").value_or("");
    edge.source.station_type_name = OptGet<std::string>(data["from"], "station_type_name").value_or("");
    edge.source.transport_type = OptGet<std::string>(data["from"], "transport_type").value_or("");
    
    edge.dest.title = OptGet<std::string>(data["to"], "title").value_or("");
    edge.dest.station_type = OptGet<std::string>(data["to"], "station_type").value_or("");
    edge.dest.station_type_name = OptGet<std::string>(data["to"], "station_type_name").value_or("");
    edge.dest.transport_type = OptGet<std::string>(data["to"], "transport_type").value_or("");
    
    return edge;
}

std::optional<Graph> ParseDirectGraph(json data) {
    Graph graph;
    if (data.contains("from") && data.contains("to")) {
        auto edge = ParseEdge(data);
        if (edge) {
            graph.graph.push_back(*edge);
            return graph;
        }
    }
    return std::nullopt;
}

std::optional<Graph> ParseTransferGraph(json data) {
    Graph graph;
    if (data.contains("details") && data["details"].is_array()) {
        for (const auto& segment : data["details"]) {
            if (segment.contains("from") && segment.contains("to")) {
                auto edge = ParseEdge(segment);
                if (edge) {
                    graph.graph.push_back(*edge);
                }
            }
        }
    }
    if (graph.graph.empty()) {
        return std::nullopt;
    }
    return graph;
}

void ParseRoutesFromJson(std::vector<Graph>& routes, json& data) {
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
}

std::expected<json, Error> GetJsonFromApi(const std::string& routes_cache_path, 
                                          const std::string& key, 
                                          const std::string& source_code, 
                                          const std::string& dest_code, 
                                          const std::string& date) {
    cpr::Response r = HTTP_GET(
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
        return std::unexpected(Error::http_error("HTTP " + std::to_string(r.status_code)));
    }

    json data;
    try {
        data = json::parse(r.text);
    } catch (const json::parse_error& e) {
        return std::unexpected(Error::unknown("Ошибка парсинга JSON от API: " + std::string(e.what())));
    }

    if (data.contains("error")) {
        std::string error_msg = ExtractApiErrorMessage(data["error"]);
        return std::unexpected(Error::unknown("API: " + error_msg));
    }

    auto cache_res = AddJsonToCache(routes_cache_path, key, data);
    if (!cache_res) {
        std::cerr << "Не удалось сохранить в кэш: " << cache_res.error().message_ << std::endl;
    }

    return data;
}