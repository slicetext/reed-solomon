#pragma once

#include <vector>
#include "GFNumber.h"

class Polynomial {
    std::vector<GFNumber> data;

    public:
        Polynomial(std::vector<GFNumber> data);

        std::vector<GFNumber> value() const;

        Polynomial operator*(GFNumber &scalar) const;

        Polynomial operator*(Polynomial &other) const;

        bool operator==(const Polynomial &other) const;
};
