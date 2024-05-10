#ifndef GOLDBACH_HPP
#define GOLDBACH_HPP

#include <vector>
#include <string>

class goldbach {
//constructor destructor
public:
    goldbach();
    ~goldbach();

    // declaraciones de las funciones
    std::vector<std::vector<int>> calculateSums(std::vector<int> numbers);  // vector
    bool isPrime(long long num);

private:
    std::vector<std::vector<int>> resultVector;


};

#endif // GoldWEBAPP_HPP