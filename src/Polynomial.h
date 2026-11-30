#pragma once

#include <vector>
#include "GFNumber.h"

class Polynomial {
    std::vector<GFNumber> data;

    public:
        Polynomial(std::vector<GFNumber> data);

        std::vector<GFNumber> value() const;

        Polynomial operator*(const GFNumber &scalar) const;

        Polynomial operator*(const Polynomial &other) const;

        Polynomial operator+(const Polynomial &other) const;

        Polynomial operator-(const Polynomial &other) const;

        Polynomial operator/(const Polynomial &other) const;
};
