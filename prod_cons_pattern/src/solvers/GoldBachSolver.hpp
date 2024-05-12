#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>
#include <string>

class GoldBachSolver {
//constructor destructor


protected:
    // vector de resultados
    std::vector<std::vector<int>> resultVector;
public:
    GoldBachSolver();
    ~GoldBachSolver();

    // declaraciones de las funciones
    bool isPrime(int64_t num);
    std::vector<std::vector<int64_t>> calculateSums(std::vector<int64_t> numbers);
};

#endif