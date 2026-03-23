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

TEST_F(CacheTest, OldDeleted) {
    json cache;
    cache["old"]["timestamp"] = std::time(nullptr) - 25 * 3600;
    cache["old"]["data"] = "old";
    cache["new"]["timestamp"] = std::time(nullptr);
    cache["new"]["data"] = "new";
    
    std::ofstream(cache_file) << cache.dump(2);
    
    auto add_res = AddJsonToCache(cache_file, "test", {{"x", 1}});
    ASSERT_TRUE(add_res.has_value());
    
    auto old_res = GetJsonFromCache(cache_file, "old");
    EXPECT_FALSE(old_res.has_value());
    
    auto new_res = GetJsonFromCache(cache_file, "new");
    EXPECT_TRUE(new_res.has_value());
}

TEST_F(CacheTest, MultipleKeys) {
    AddJsonToCache(cache_file, "key1", {{"value", 1}});
    AddJsonToCache(cache_file, "key2", {{"value", 2}});
    AddJsonToCache(cache_file, "key3", {{"value", 3}});
    
    auto load1 = GetJsonFromCache(cache_file, "key1");
    auto load2 = GetJsonFromCache(cache_file, "key2");
    auto load3 = GetJsonFromCache(cache_file, "key3");
    
    EXPECT_TRUE(load1.has_value());
    EXPECT_TRUE(load2.has_value());
    EXPECT_TRUE(load3.has_value());
    EXPECT_EQ(load1.value()["value"], 1);
    EXPECT_EQ(load2.value()["value"], 2);
    EXPECT_EQ(load3.value()["value"], 3);
}

TEST_F(CacheTest, OverwriteKey) {
    AddJsonToCache(cache_file, "key", {{"value", 1}});
    AddJsonToCache(cache_file, "key", {{"value", 2}});
    
    auto load = GetJsonFromCache(cache_file, "key");
    EXPECT_TRUE(load.has_value());
    EXPECT_EQ(load.value()["value"], 2);
}

TEST_F(CacheTest, EmptyData) {
    json empty;
    auto save = AddJsonToCache(cache_file, "empty", empty);
    EXPECT_TRUE(save.has_value());
    
    auto load = GetJsonFromCache(cache_file, "empty");
    EXPECT_TRUE(load.has_value());
    EXPECT_TRUE(load.value().empty());
}

TEST_F(CacheTest, LargeData) {
    json large;
    for (int i = 0; i < 100; i++) {
        large["arr"][i] = i;
    }
    
    auto save = AddJsonToCache(cache_file, "large", large);
    EXPECT_TRUE(save.has_value());
    
    auto load = GetJsonFromCache(cache_file, "large");
    EXPECT_TRUE(load.has_value());
    EXPECT_EQ(load.value()["arr"].size(), 100);
}