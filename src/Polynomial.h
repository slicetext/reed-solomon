#pragma once

#include <deque>
#include "GFNumber.h"

struct PolyDivResult;

class Polynomial {
    std::deque<GFNumber> data;

    public:
        Polynomial(std::deque<GFNumber> data);

        const std::deque<GFNumber>& value() const noexcept;

        GFNumber evaluateAt(const GFNumber &xval) const;

        int degree() const;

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
