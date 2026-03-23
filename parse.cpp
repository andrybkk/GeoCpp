#include "parse.hpp"

template<typename T>
std::optional<T> OptGet(const json& data, const std::string& name) {
    if (data.contains(name) && !data[name].is_null()) {
        return data[name];
    }
    return std::nullopt;
}

template<typename T>
std::expected<T, std::string> ExpGet(const json& data, const std::string& name) {
    auto res = OptGet<T>(data, name);
    if (res) {
        return *res;
    }
    return std::unexpected("Ошибка с полем" + name );
}

std::optional<Edge> ParseEdge(json data){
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


std::optional<Graph> ParseDirectGraph(json data){
    Graph graph;
    json& segment = data;
    if (segment.contains("from") && segment.contains("to")) {
        auto edge = ParseEdge(segment);
        if (edge) {
            graph.graph.push_back(*edge);
            return graph;
        }
    }
    return std::nullopt;
    
}

std::optional<Graph> ParseTransferGraph(json data){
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