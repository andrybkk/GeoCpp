#pragma once

#include "cities_codes_cache.hpp"
#include "api_key.hpp"
#include <filesystem>
namespace fs = std::filesystem;

const std::string GetCachePath(std::string cache_file);

std::string TrimTime(const std::string& iso_time);