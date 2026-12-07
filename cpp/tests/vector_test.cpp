#include <gtest/gtest.h>
#include "../my_std.hpp"

TEST(Vector, PushBackGrows) {
    my_std::vector<int> v;
    for (int i = 0; i < 10; ++i) v.push_back(i);
    EXPECT_EQ(v.size(), 10);
    EXPECT_EQ(v[9], 9);
}
