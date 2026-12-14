#pragma once
# include <cstdint>
#include <ostream>

class GFNumber {
    uint8_t data;

    public:
        GFNumber();
        GFNumber(uint8_t data);

        GFNumber operator+(const GFNumber& other) const;
        GFNumber operator-(const GFNumber& other) const;
        GFNumber operator*(const GFNumber& other) const;
        GFNumber operator/(const GFNumber& other) const;
        bool operator==(const GFNumber& other) const;

        friend std::ostream& operator<<(std::ostream &out, GFNumber const& data) {
            return out << +data.data;
        }

        char asChar() const {
            return data;
        }
};

