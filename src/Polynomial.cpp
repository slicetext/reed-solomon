#include <algorithm>
#include <vector>
#include "GFNumber.h"
#include "Polynomial.h"

Polynomial::Polynomial(std::vector<GFNumber> data) : data(data) {}

std::vector<GFNumber> Polynomial::value() const {
    return data;
}

Polynomial Polynomial::operator*(const GFNumber &scalar) const {
    std::vector<GFNumber> temp = data;
    for(int i = 0; i < temp.size(); i++) {
        temp[i] = temp[i] * scalar;
    }
    return Polynomial(temp);
}

Polynomial Polynomial::operator*(const Polynomial &other) const {
    std::vector<GFNumber> temp(data.size() + other.data.size() - 1);

    for(int i = 0; i < temp.size(); i++) {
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

    std::vector<GFNumber> result(longest);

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
    int pop_index = 0;
    while(pop_index < result.size() && result[pop_index] == GFNumber(0)) {
        pop_index++;
    }
    if(pop_index > 0) {
        std::vector<GFNumber> resized(result.size() - pop_index);
        for(int i = pop_index; i < result.size(); i++) {
            resized[i - pop_index] = result[i];
        }
        return resized;
    }
    return result;

}

// Adding and subtracting are equivelant
Polynomial Polynomial::operator-(const Polynomial &other) const {
    return *this + other;
}

Polynomial Polynomial::operator/(const Polynomial &other) const {
}

