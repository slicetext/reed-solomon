#pragma once

#include <deque>
#include "GFNumber.h"

struct PolyDivResult;

class Polynomial {
    std::deque<GFNumber> data;

    Polynomial belowDegree(int n) const;

    public:
        Polynomial(std::deque<GFNumber> data);

        std::deque<GFNumber> value() const;

        GFNumber evaluateAt(const GFNumber &xval) const;

        Polynomial operator*(const GFNumber &scalar) const;

        Polynomial operator*(const Polynomial &other) const;

        Polynomial operator+(const Polynomial &other) const;

        Polynomial operator-(const Polynomial &other) const;

        PolyDivResult operator/(const Polynomial &other) const;
};

struct PolyDivResult {
    Polynomial quotient;
    Polynomial remainder;
};
