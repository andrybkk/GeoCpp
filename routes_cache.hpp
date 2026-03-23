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
#include <fstream>
#include <ctime>
#include "parse.hpp"
#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "tools.hpp"
#include "routes_cache.hpp"
#include "error_handlers.hpp"

using json = nlohmann::json;

void AddJsonToCache(const std::string& routes_cache_path, 
                    const std::string& key, const json& data);

bool GetJsonFromCache(const std::string& routes_cache_path, 
                      const std::string& key, json& data);
