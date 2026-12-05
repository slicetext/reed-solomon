#pragma once
#include "Polynomial.h"
#include "GFNumber.h"
#include <vector>

Polynomial encode(Polynomial data, std::vector<GFNumber> xvals);
