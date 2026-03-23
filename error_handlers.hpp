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

enum class ErrorCode{
    HttpError, 
    CacheError,
    CityNotFound,
    Unknown
    /////////////// ..........
};

struct Error{
    ErrorCode code_;
    std::string message_;

    Error(ErrorCode code, std::string message)
    : code_(code), message_(message) {}

    static Error city_not_found(const std::string& city) {
        return Error(ErrorCode::CityNotFound, "Город не найден: " + city);
    }

};

