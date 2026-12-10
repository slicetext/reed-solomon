#pragma once
#include "GFNumber.h"
#include "Polynomial.h"
#include <vector>
#include <tuple>

namespace internal {
    Polynomial lagrangeInterpolation(Polynomial data, std::vector<GFNumber> xvals, int n);

    std::tuple<Polynomial, Polynomial, Polynomial> extendedEuclideanAlgorithm(Polynomial n, Polynomial d, int stopThreshold);
}

Polynomial decode(Polynomial data, std::vector<GFNumber> xvals, int k);

