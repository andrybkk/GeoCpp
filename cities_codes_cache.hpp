#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include "api_key.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

void UpdateYandexCodes(std::string yandex_codes_path);

void MakeActualYandexCodes(const std::string yandex_codes_path);

std::string GetYandexCode(std::string city_name, const std::string yandex_codes_path);


