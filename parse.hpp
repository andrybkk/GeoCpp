#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <memory>
#include <optional>
#include <expected>

#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"
#include "routes_cache.hpp"
#include "error_handlers.hpp"
#include <cpr/cpr.h>
using json = nlohmann::json;


struct Vertex{
    std::string title;
    std::string station_type;
    std::string station_type_name;
    std::string transport_type;
};

struct Source : Vertex{
};

struct Dest : Vertex{
};

struct Edge{
    std::string start_date;
    std::string departure;
    std::string arrival;
    int duration;
    Source source;
    Dest dest;
};

struct Graph{
    std::vector<Edge> graph;
};

std::optional<Edge> ParseEdge(json data);

std::optional<Graph> ParseDirectGraph(json data);
std::optional<Graph> ParseTransferGraph(json data);

void ParseRoutesFromJson(std::vector<Graph>& routes, json& data);

std::expected<json, Error> GetJsonFromApi(const std::string& routes_cache_path, const std::string& key, 
                                          const std::string& source_code, const std::string& dest_code, 
                                          const std::string& date);