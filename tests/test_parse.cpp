#include <gtest/gtest.h>
#include "../parse/parse.hpp"

class ParseTest : public ::testing::Test {
};

TEST_F(ParseTest, DirectRoute) {
    json segment;
    segment["from"]["title"] = "Москва";
    segment["to"]["title"] = "СПб";
    segment["departure"] = "2024-03-30T10:00:00";
    segment["arrival"] = "2024-03-30T12:00:00";
    segment["start_date"] = "2024-03-30";
    
    auto graph = ParseDirectGraph(segment);
    ASSERT_TRUE(graph);
    EXPECT_EQ(graph->graph[0].source.title, "Москва");
}

TEST_F(ParseTest, WithTransfer) {
    json segment;
    json details = json::array();
    
    json seg1;
    seg1["from"]["title"] = "Москва";
    seg1["to"]["title"] = "Казань";
    seg1["departure"] = "2024-03-30T10:00:00";
    seg1["arrival"] = "2024-03-30T12:00:00";
    seg1["start_date"] = "2024-03-30";
    
    json seg2;
    seg2["from"]["title"] = "Казань";
    seg2["to"]["title"] = "СПб";
    seg2["departure"] = "2024-03-30T14:00:00";
    seg2["arrival"] = "2024-03-30T16:00:00";
    seg2["start_date"] = "2024-03-30";
    
    details.push_back(seg1);
    details.push_back(seg2);
    segment["details"] = details;
    
    auto graph = ParseTransferGraph(segment);
    ASSERT_TRUE(graph);
    EXPECT_EQ(graph->graph.size(), 2);
}