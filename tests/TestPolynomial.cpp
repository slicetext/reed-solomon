#include <gtest/gtest.h>
#include "Polynomial.h"
#include "GFNumber.h"

TEST(Polynomial, PolyScale) {
    Polynomial a = Polynomial({2, 1, 7});
    GFNumber b = GFNumber(3);
    EXPECT_EQ(((a * b).value()), (Polynomial({6,3,9}).value()));
}

TEST(Polynomial, PolyMult) {
    Polynomial a = Polynomial({2, 1, 7});
    Polynomial b = Polynomial({3, 4, 8});
    EXPECT_EQ(((a * b).value()), (Polynomial({6,11,29, 20, 56}).value()));
}
