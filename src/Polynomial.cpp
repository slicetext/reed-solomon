#include <vector>
#include "GFNumber.h"
#include "Polynomial.h"

Polynomial::Polynomial(std::vector<GFNumber> data) : data(data) {}

std::vector<GFNumber> Polynomial::value() const {
    return data;
}

Polynomial Polynomial::operator*(GFNumber &scalar) const {
    std::vector<GFNumber> temp = data;
    for(int i = 0; i < temp.size(); i++) {
        temp[i] = temp[i] * scalar;
    }
    return Polynomial(temp);
}

Polynomial Polynomial::operator*(Polynomial &other) const {
    std::vector<GFNumber> temp(data.size() + other.data.size() - 1);

    for(int i = 0; i < temp.size(); i++) {
        for(int j = 0; j < other.value().size(); j++) {
            temp[i + j] = data[i] * other.value()[j] + temp[i + j];
        }
    }
    return Polynomial(temp);
}

bool Polynomial::operator==(const Polynomial &other) const {
    return data == other.value();
}
