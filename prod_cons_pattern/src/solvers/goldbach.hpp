#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>
#include <string>

// struct con los resultados de goldbach
struct GoldbachResult {
    int count;
};

// declaraciones de las funciones
std::string calculateAndPrintSums(long long number);  // Usa std::string
bool isPrime(long long num);

#endif