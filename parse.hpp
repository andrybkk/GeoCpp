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

struct Routes{
    std::vector<Graph> Routes;
    std::string key;
};

std::optional<Edge> ParseEdge(json data);

std::optional<Graph> ParseDirectGraph(json data);
std::optional<Graph> ParseTransferGraph(json data);
