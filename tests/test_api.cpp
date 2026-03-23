#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <fstream>
#include "../parse/parse.hpp"
#include "mocks/mock_http_client.hpp"

using ::testing::_;
using ::testing::Return;

class ApiTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache_file = "test_routes_cache.json";
        std::ofstream(cache_file) << "{}";
    }
    
    void TearDown() override {
        std::filesystem::remove(cache_file);
    }
    
    std::string cache_file;
    std::string key = "Москва-Казань-2024-03-30";
    std::string from = "c213";
    std::string to = "c62";
    std::string date = "2024-03-30";
};

TEST_F(ApiTest, Success) {
    json response = {{"segments", json::array()}};
    
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = response.dump();
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_TRUE(result.has_value());
}

TEST_F(ApiTest, HttpError) {
    cpr::Response mock;
    mock.status_code = 400;
    mock.text = "Bad Request";
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, ApiError) {
    json error = {{"error", {{"text", "Неверная дата"}}}};
    
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = error.dump();
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, InvalidJson) {
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = "not json";
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, EmptyResponse) {
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = "";
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, ServerError) {
    cpr::Response mock;
    mock.status_code = 500;
    mock.text = "Internal Server Error";
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, Unauthorized) {
    cpr::Response mock;
    mock.status_code = 401;
    mock.text = "Unauthorized";
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_FALSE(result.has_value());
}

TEST_F(ApiTest, EmptySegments) {
    json response = {{"segments", json::array()}};
    
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = response.dump();
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_TRUE(result.has_value());
    EXPECT_TRUE(result.value()["segments"].empty());
}

TEST_F(ApiTest, ComplexResponse) {
    json response;
    response["segments"][0]["from"]["title"] = "Москва";
    response["segments"][0]["to"]["title"] = "Казань";
    response["segments"][0]["departure"] = "2024-03-30T10:00:00";
    response["segments"][0]["arrival"] = "2024-03-30T12:00:00";
    
    cpr::Response mock;
    mock.status_code = 200;
    mock.text = response.dump();
    
    EXPECT_CALL(MockHttpClient::Instance(), Get(_, _))
        .WillOnce(Return(mock));
    
    auto result = GetJsonFromApi(cache_file, key, from, to, date);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value()["segments"][0]["from"]["title"], "Москва");
}