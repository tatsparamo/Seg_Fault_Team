#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>
#include <string>

//constructor destructor
public:
    goldbach();
    ~goldbach();

    // declaraciones de las funciones
    std::string calculateAndPrintSums(long long number);  // Usa std::string
    bool isPrime(long long num);

private:
    std::vector<std::vector<int>> resultVector;

#endif