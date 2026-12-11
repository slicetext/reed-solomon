#include "Encode.h"
#include "Polynomial.h"
#include "GFNumber.h"
#include <vector>

Polynomial encode(Polynomial data, std::vector<GFNumber> xvals) {
    std::deque<GFNumber> result(xvals.size());
    for(int i = 0; i < xvals.size(); i++) {
        result[i] = data.evaluateAt(xvals[i]);
    }
    return Polynomial(result);
}
