#pragma once

#include <iostream>
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <expected>
#include <filesystem>
#include "../error_handlers.hpp"
#include "../api_key.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

std::expected<void, Error> UpdateYandexCodes(const std::string& yandex_codes_path);
std::expected<void, Error> MakeActualYandexCodes(const std::string& yandex_codes_path);
std::expected<std::string, Error> GetYandexCode(const std::string& city_name, const std::string& yandex_codes_path);
