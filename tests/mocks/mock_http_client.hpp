#pragma once

#include <gmock/gmock.h>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;


class MockHttpClient {
public:
    MOCK_METHOD(cpr::Response, Get, (const cpr::Url&, const cpr::Parameters&), ());
    
    static MockHttpClient& Instance() {
        static MockHttpClient instance;
        return instance;
    }
};

inline cpr::Response MockGet(const cpr::Url& url, const cpr::Parameters& params) {
    return MockHttpClient::Instance().Get(url, params);
}