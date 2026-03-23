#pragma once

#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include "error_handlers.hpp"
#include <filesystem>
#include <expected>
namespace fs = std::filesystem;

struct Graph;
const std::string GetCachePath(std::string cache_file);

std::string TrimTime(const std::string& iso_time);
