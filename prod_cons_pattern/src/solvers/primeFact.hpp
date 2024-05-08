#include <vector>
#include <utility>
#include <cstdint>

#ifndef PRIME_FACT_H
#define PRIME_FACT_H

// Declaración de la función para factorizar un número en sus factores primos.
std::vector<std::pair<int64_t, int>> factorize(int64_t n);
void processInput();

#endif // PRIME_FACT_H