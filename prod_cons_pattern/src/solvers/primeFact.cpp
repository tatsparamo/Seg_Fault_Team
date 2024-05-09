#include "primeFact.hpp"
#include <iostream>
#include <sstream>
#include <limits>
#include <cmath>

std::vector<std::pair<int64_t, int>> factorize(int64_t n) {
    std::vector<std::pair<int64_t, int>> factors;
    if (n <= 1) return factors;

    int count = 0;
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    if (count > 0) factors.push_back({2, count});

    for (int64_t i = 3; i <= sqrt(n); i += 2) {
        count = 0;
        while (n % i == 0) {
            n /= i;
            count++;
        }
        if (count > 0) factors.push_back({i, count});
    }
    if (n > 2) factors.push_back({n, 1});
    return factors;
}