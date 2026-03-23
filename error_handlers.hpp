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
    DateNotFound, 
    Unknown
};

struct Error{
    ErrorCode code_;
    std::string message_;

    Error(ErrorCode code, std::string message)
    : code_(code), message_(message) {}

    static Error city_not_found(const std::string& city) {
        return Error(ErrorCode::CityNotFound, "Город не найден: " + city);
    }
    static Error date_not_found(const std::string& date) {
        return Error(ErrorCode::DateNotFound, "Дата не найдена: " + date);
    }
    static Error unknown(const std::string& log) {
        return Error(ErrorCode::Unknown, "Неизвестная ошибка: " + log);
    }

    static Error cache_error(const std::string& log) {
        return Error(ErrorCode::CacheError, "Проблема с кэшем: " + log);
    }

    static Error http_error(const std::string& log) {
        return Error(ErrorCode::HttpError, "Проблема с сервером: " + log);
    }


};

