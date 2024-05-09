#include <vector>
#include <utility>
#include <cstdint>
#include <map>

#ifndef PRIME_FACT_H
#define PRIME_FACT_H

// Declaración de la función para factorizar un número en sus factores primos.
std::vector<std::pair<int64_t, int>> factorize(int64_t n);

// Declaración de la función para factorizar un vector de números en sus factores primos.
std::map<int64_t, std::vector<std::pair<int64_t, int>>> factorize_vector(const std::vector<int64_t>& numbers);

#endif // PRIME_FACT_H