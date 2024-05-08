#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>

// struct con los resultados de goldbach
struct GoldbachResult {
    int count;
};

// declaraciones de las funciones
void processInput();
void calculateAndPrintSums(long long number);
bool isPrime(long long num);

#endif