#include <gtest/gtest.h>
#include "Encode.h"

TEST(Encode, encode) {
    EXPECT_EQ( (encode(Polynomial({3, 4, 2}), {0, 1, 2}).value()), (Polynomial({2, 5, 6}).value()) );
}
