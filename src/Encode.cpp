#include "Encode.h"
#include "Polynomial.h"
#include "GFNumber.h"
#include <vector>

Polynomial encode(Polynomial data, std::vector<GFNumber> xvals) {
    std::deque<GFNumber> result(data.value().size());
    for(int i = 0; i < data.value().size(); i++) {
        result[i] = data.evaluateAt(xvals[i]);
    }
    return Polynomial(result);
}
