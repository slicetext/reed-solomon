#include "Decode.h"
#include "GFNumber.h"
#include "Polynomial.h"
#include <deque>
#include <stdexcept>
#include <vector>
#include <tuple>

namespace internal {
    Polynomial lagrangeInterpolation(Polynomial data, std::vector<GFNumber> xvals, int n) {
        std::deque<GFNumber> result(n);

        for(int i = 0; i < n; i++) {
            Polynomial numerator = Polynomial({1});
            GFNumber denominator = 1;
            for(int j = 0; j < n; j++) {
                if(i != j) {
                    // A negative is equal to a positive because 0 - a = a
                    Polynomial num = Polynomial({1, xvals[j]});
                    GFNumber denom = xvals[i] - xvals[j];

                    numerator = numerator * num;
                    denominator = denominator * denom;
                }
            }

            for(int j = 0; j < numerator.value().size(); j++) {
                result[j] = result[j] + (numerator.value()[j] / denominator) * data.value()[i];
            }
        }
        return Polynomial(result);
    }

    std::tuple<Polynomial, Polynomial, Polynomial> extendedEuclideanAlgorithm(Polynomial n, Polynomial d, int stopThreshold) {
        Polynomial x0 = Polynomial({1});
        Polynomial x1 = Polynomial({0});
        Polynomial y0 = Polynomial({0});
        Polynomial y1 = Polynomial({1});

        while(d.degree() >= stopThreshold) {
            auto temp = n / d;
            n = d;
            d = temp.remainder;

            auto old_x0 = x0;
            x0 = x1;
            x1 = old_x0 - (temp.quotient * x1);
            auto old_y0 = y0;
            y0 = y1;
            y1 = old_y0 - (temp.quotient * y1);
        }
        return std::make_tuple(d, x1, y1);
    }
}

Polynomial decode(Polynomial data, std::vector<GFNumber> xvals, int k) {
    auto g_0 = internal::lagrangeInterpolation(data, xvals, xvals.size());
    Polynomial g_1 = Polynomial({1});
    for(GFNumber i : xvals) {
        g_1 = g_1 * Polynomial({1, i});
    }
    int stopThreshold = (data.value().size() + k) / 2;
    auto temp = internal::extendedEuclideanAlgorithm(g_1, g_0, stopThreshold);
    auto r = std::get<0>(temp);
    auto u = std::get<1>(temp);
    auto v = std::get<2>(temp);

    auto result = r / v;

    if(result.remainder.value() != Polynomial({0}).value()) {
        throw std::runtime_error("Bad decode");
    }

    return result.quotient;
}
