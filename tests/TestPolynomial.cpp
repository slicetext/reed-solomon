#include <gtest/gtest.h>
#include "Polynomial.h"
#include "GFNumber.h"

TEST(Polynomial, PolyScale) {
    Polynomial a = Polynomial({2, 1, 7});
    GFNumber b = GFNumber(3);
    EXPECT_EQ(((a * b)), (Polynomial({6,3,21})));
}
