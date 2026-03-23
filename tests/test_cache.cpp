#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>
#include "../routes_cache/routes_cache.hpp"

namespace fs = std::filesystem;

class CacheTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache_file = "test_cache.json";
        std::ofstream(cache_file) << "{}";
    }
    
    void TearDown() override {
        fs::remove(cache_file);
    }
    
    std::string cache_file;
};

TEST_F(CacheTest, SaveAndLoad) {
    json data = {{"city", "Москва"}};
    
    auto save = AddJsonToCache(cache_file, "moscow", data);
    EXPECT_TRUE(save.has_value());
    
    auto load = GetJsonFromCache(cache_file, "moscow");
    EXPECT_TRUE(load.has_value());
    EXPECT_EQ(load.value()["city"], "Москва");
}

TEST_F(CacheTest, KeyNotFound) {
    auto load = GetJsonFromCache(cache_file, "no_such_key");
    EXPECT_FALSE(load.has_value());
}

TEST_F(CacheTest, MaxSize) {
    for (int i = 0; i < 150; i++) {
        AddJsonToCache(cache_file, "key_" + std::to_string(i), {{"n", i}});
    }
    
    std::ifstream file(cache_file);
    json cache;
    file >> cache;
    
    EXPECT_LE(cache.size(), 100);
}

TEST_F(CacheTest, OldDeleted) {
    json cache;
    cache["old"]["timestamp"] = std::time(nullptr) - 25 * 3600;
    cache["old"]["data"] = "old";
    cache["new"]["timestamp"] = std::time(nullptr);
    cache["new"]["data"] = "new";
    
    std::ofstream(cache_file) << cache.dump(2);
    
    AddJsonToCache(cache_file, "test", {{"x", 1}});
    
    EXPECT_FALSE(GetJsonFromCache(cache_file, "old").has_value());
    EXPECT_TRUE(GetJsonFromCache(cache_file, "new").has_value());
}