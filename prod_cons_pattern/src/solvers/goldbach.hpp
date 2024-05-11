#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>
#include <string>

class goldbach {
//constructor destructor


protected:
    // vector de resultados
    std::vector<std::vector<int>> resultVector;
public:
    goldbach();
    ~goldbach();

    // declaraciones de las funciones
    std::vector<std::vector<int>> calculateSums(std::vector<int> numbers);  // vector
    bool isPrime(long long num);
};

#endif // GoldWEBAPP_HPP