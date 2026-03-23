#pragma once

#include <string>
#include <filesystem>
#include <vector>
#include <expected>
#include "error_handlers.hpp"

namespace fs = std::filesystem;

std::expected<std::string, Error> GetCachePath(const std::string& cache_file);
std::string TrimTime(const std::string& iso_time);
std::expected<void, Error> ValidateDate(const std::string& date);