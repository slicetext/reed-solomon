#include <gtest/gtest.h>
#include <vector>
#include "Decode.h"
#include "Polynomial.h"
#include "GFNumber.h"
#include "Encode.h"

TEST(Decode, Lagrange) {
    using namespace internal;
    Polynomial a = Polynomial({2, 5, 6});
    std::vector<GFNumber> xvals = {0, 1, 2};

    EXPECT_EQ( (lagrangeInterpolation(a, xvals, 3).value()), (Polynomial({3, 4, 2}).value()) );
}

TEST(Decode, DecodeEasy) {
    using namespace internal;
    Polynomial a = Polynomial({2, 5, 6});
    std::vector<GFNumber> xvals = {0, 1, 2};

    EXPECT_EQ( (decode(a, xvals, 3).value()), (Polynomial({3, 4, 2}).value()) );
}

TEST(Decode, AllThrough) {
    using namespace internal;
    Polynomial a = Polynomial({2, 5, 6});
    std::vector<GFNumber> xvals = {0, 1, 2, 3, 4};
    Polynomial d = encode(a, xvals);
    auto values = d.value();
    values[1] = 217;

    EXPECT_EQ( (decode(a, xvals, 3).value()), (Polynomial({3, 4, 2}).value()) );
}
