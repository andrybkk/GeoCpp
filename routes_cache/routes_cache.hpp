#pragma once

#include <fstream>
#include <ctime>
#include <optional>
#include <expected>
#include <nlohmann/json.hpp>
#include "../parse/parse.hpp"
#include "../error_handlers.hpp"

using json = nlohmann::json;

std::expected<void, Error> AddJsonToCache(const std::string& routes_cache_path,
                                          const std::string& key,
                                          const json& data);

std::expected<json, Error> GetJsonFromCache(const std::string& routes_cache_path,
                                            const std::string& key);