#include "gtest/gtest.h"
#include "func.hpp"

TEST(TestSplit, correctOutIP){
    std::vector<std::string> a{"113.162.145.156", "111", "0"};
    ASSERT_TRUE(split("113.162.145.156	111	0", '\t') == a);
}

TEST(TestSplit, correctOutPartIp){
    std::vector<std::string> a{"113", "162", "145", "156"};
    ASSERT_TRUE(split("113.162.145.156", '.') == a);

    a = {"123", "234", "121", "4"};
    ASSERT_TRUE(split("123.234.121.4", '.') == a);
}

