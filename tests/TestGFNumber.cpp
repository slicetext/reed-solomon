#include <gtest/gtest.h>
#include "GFNumber.h"

TEST(GFNumber, GFAdd) {
    EXPECT_EQ( (GFNumber(5) + GFNumber(3)), (GFNumber(6)) );
}

TEST(GFNumber, GFSub) {
    EXPECT_EQ( (GFNumber(19) - GFNumber(7)), (GFNumber(20)) );
}

TEST(GFNumber, GFMul) {
    EXPECT_EQ( (GFNumber(20) * GFNumber(3)), (GFNumber(60)) );
}

TEST(GFNumber, GFDiv) {
    EXPECT_EQ( (GFNumber(9) / GFNumber(6)), (GFNumber(141)) );
}
