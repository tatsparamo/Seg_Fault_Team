#include "primeFact.hpp"
#include <iostream>
#include <sstream>
#include <cmath>

#include "primeFact.hpp"
#include <iostream>
#include <sstream>
#include <cmath>
#include <map>
#include <vector>

//  Factoriza un número entero en sus factores primos.
std::vector<std::pair<int64_t, int>> factorize(int64_t n) {
    std::vector<std::pair<int64_t, int>> factors;
    if (n <= 1) return factors;  //  Retorna vacío si n es 1 o menos.

    int count = 0;  //  Contador para la cantidad de veces que un primo divide a n.
    while (n % 2 == 0) {  //  Extrae todos los factores de 2.
        n /= 2;
        count++;
    }
    if (count > 0) factors.push_back({2, count});  //  Añade 2 y su frecuencia si es un factor.

    for (int64_t i = 3; i <= sqrt(n); i += 2) {  //  Comienza a verificar desde el primer impar.
        count = 0;
        while (n % i == 0) {  //  Extrae todos los factores de i.
            n /= i;
            count++;
        }
        if (count > 0) factors.push_back({i, count});  //  Añade i y su frecuencia si es un factor.
    }
    if (n > 2) factors.push_back({n, 1});  //  Añade el último factor primo si es mayor que 2.
    return factors;
}

// Factoriza un vector de números en sus factores primos.
std::map<int64_t, std::vector<std::pair<int64_t, int>>> factorize_vector(const std::vector<int64_t>& numbers) {
    std::map<int64_t, std::vector<std::pair<int64_t, int>>> result;  //  Mapa para almacenar los factores de cada número.
    for (int64_t number : numbers) {  //  Aplica factorize a cada número en el vector.
        result[number] = factorize(number);
    }
    return result;  //  Retorna el mapa de números y sus factores primos.
}