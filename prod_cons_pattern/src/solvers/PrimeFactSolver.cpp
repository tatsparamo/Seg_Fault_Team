#include "PrimeFactSolver.hpp"
#include <utility>
#include <cmath>

// Implementación del método para factorizar un número en sus factores primos.
std::vector<std::pair<int64_t, int>> PrimeFactSolver::factorize(int64_t n) {
    std::vector<std::pair<int64_t, int>> factors;
    if (n <= 1) return factors; // Retorna vacío si n es 1 o menos.

    // Extrae todos los factores de 2.
    int count = 0;
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    if (count > 0) factors.push_back({2, count});

    // Comienza a verificar desde el primer impar.
    for (int64_t i = 3; i * i <= n; i += 2) {
        count = 0;
        while (n % i == 0) { // Extrae todos los factores de i.
            n /= i;
            count++;
        }
        if (count > 0) factors.push_back({i, count});
    }
    
    // Añade el último factor primo si es mayor que 2.
    if (n > 2) factors.push_back({n, 1});
    return factors;
}

// Implementación del método para factorizar un vector de números en sus factores primos.
std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>> PrimeFactSolver::factorize_vector(const std::vector<int64_t>& numbers) {
    std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>> orderedResults;
    for (int64_t number : numbers) {
        auto factors = factorize(number);
        orderedResults.push_back({number, factors});
    }
    return orderedResults;
}