#include <gtest/gtest.h>
#include "Polynomial.h"
#include "GFNumber.h"

TEST(Polynomial, PolyScale) {
    Polynomial a = Polynomial({2, 1, 7});
    GFNumber b = GFNumber(3);
    EXPECT_EQ(((a * b).value()), (Polynomial({6,3,9}).value()));
}

TEST(Polynomial, PolyEval) {
    Polynomial a = Polynomial({3, 4, 2});
    EXPECT_EQ( (a.evaluateAt(0)), (2) );
    EXPECT_EQ( (a.evaluateAt(1)), (5) );
    EXPECT_EQ( (a.evaluateAt(2)), (6) );
}

TEST(Polynomial, PolyMult) {
    Polynomial a = Polynomial({2, 1, 7});
    Polynomial b = Polynomial({3, 4, 8});
    EXPECT_EQ(((a * b).value()), (Polynomial({6,11,29, 20, 56}).value()));
}

TEST(Polynomial, PolyAdd) {
    Polynomial a = Polynomial({1, 3, 2, 1, 7});
    Polynomial b = Polynomial({3, 4, 8});
    EXPECT_EQ( ((a + b).value()), (Polynomial({1, 3, 1, 5, 15}).value()) );
}

TEST(Polynomial, PolySub) {
    Polynomial a = Polynomial({3, 1, 7});
    Polynomial b = Polynomial({3, 4, 8});
    EXPECT_EQ( ((a + b).value()), (Polynomial({5, 15}).value()) );
}

TEST(Polynomial, PolyDiv) {
    Polynomial a = Polynomial({7, 3, 2, 2, 3});
    Polynomial b = Polynomial({3, 1, 2});
    EXPECT_EQ( ((a / b).quotient.value()), (Polynomial({246, 83, 96}).value()) );
    EXPECT_EQ( ((a / b).remainder.value()), (Polynomial({196, 195}).value()) );
}
