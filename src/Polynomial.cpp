#include <algorithm>
#include <stdexcept>
#include <deque>
#include "GFNumber.h"
#include "Polynomial.h"

namespace {
    std::deque<GFNumber> removeLeadingZeros(std::deque<GFNumber> polynomial) {
        if(polynomial.empty()) {
            return {GFNumber(0)};
        }

        while(polynomial.size() > 1 && polynomial[0] == GFNumber(0)) {
            polynomial.pop_front();
        }
        return polynomial;
    }
}

Polynomial::Polynomial(std::deque<GFNumber> data) : data(data) {}

const std::deque<GFNumber>& Polynomial::value() const noexcept {
    return data;
}

GFNumber Polynomial::evaluateAt(const GFNumber &xval) const {
    GFNumber sum = 0;
    for(int i = 0; i < data.size(); i++) {
        int degree = data.size() - i - 1;
        GFNumber term = data[i];
        // Apply xval
        for(int j = 0; j < degree; j++) {
            term = term * xval;
        }
        sum = sum + term;
    }
    return sum;
}

int Polynomial::degree() const {
    return removeLeadingZeros(data).size() - 1;
}

Polynomial Polynomial::operator*(const GFNumber &scalar) const {
    std::deque<GFNumber> temp = data;
    for(int i = 0; i < data.size(); i++) {
        temp[i] = temp[i] * scalar;
    }
    return Polynomial(temp);
}

Polynomial Polynomial::operator*(const Polynomial &other) const {
    std::deque<GFNumber> temp(data.size() + other.data.size() - 1);

    for(int i = 0; i < data.size(); i++) {
        for(int j = 0; j < other.value().size(); j++) {
            temp[i + j] = data[i] * other.value()[j] + temp[i + j];
        }
    }
    return Polynomial(temp);
}

Polynomial Polynomial::operator+(const Polynomial &other) const {
    auto this_size = data.size();
    auto other_size = other.data.size();
    auto longest = std::max(this_size, other_size);

    std::deque<GFNumber> result(longest);

    // There's got to be a better way to do this
    int offset;
    if(this_size > other_size) {
        auto diff = this_size - other_size;
        for(offset = 0; offset < diff; offset++) {
            result[offset] = data[offset];
        }
        for(int i = offset; i < longest; i++) {
            result[i] = data[i] + other.data[i - offset];
        }
    } else if(other_size > this_size) {
        auto diff = other_size - this_size;
        for(offset = 0; offset < diff; offset++) {
            result[offset] = other.data[offset];
        }
        for(int i = offset; i < longest; i++) {
            result[i] = data[i - offset] + other.data[i];
        }
    } else {
        for(int i = 0; i < longest; i++) {
            result[i] = data[i] + other.data[i];
        }
    }

    return removeLeadingZeros(result);
}

// Adding and subtracting are equivelant
Polynomial Polynomial::operator-(const Polynomial &other) const {
    return *this + other;
}

PolyDivResult Polynomial::operator/(const Polynomial &other) const {
    Polynomial remainder = removeLeadingZeros(this->value());
    Polynomial denominator = removeLeadingZeros(other.value());

    // Division by zero
    std::deque zero = {GFNumber(0)};
    if(denominator.value() == zero) {
        throw std::invalid_argument("Div by zero");
    }
    // Numerator smaller than denominator
    if (remainder.value().size() < denominator.value().size()) {
        return PolyDivResult{Polynomial({GFNumber(0)}), remainder};
    }
    auto quotient = std::deque<GFNumber>(remainder.value().size() - denominator.value().size() + 1);

    for(int i = 0; i < quotient.size(); i++) {
        GFNumber firstTermResult = remainder.value()[0]/ denominator.value()[0];
        quotient[i] = firstTermResult;

        Polynomial subtractor = denominator * firstTermResult;
        // Subtract subtractor from front of remainder
        for(int j = 0; j < subtractor.data.size(); j++) {
            remainder.data[j] = remainder.data[j] - subtractor.data[j];
        }

        remainder.data.pop_front();
    }

    return PolyDivResult{Polynomial(quotient), Polynomial(removeLeadingZeros(remainder.value()))};
}

