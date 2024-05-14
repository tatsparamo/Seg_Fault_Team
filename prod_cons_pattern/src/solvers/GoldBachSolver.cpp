// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>
#include "GoldBachSolver.hpp"
#include <iostream>
#include <cmath>
#include <sstream>
#include <vector>
#include <cstdint>

GoldBachSolver::GoldBachSolver(){}
GoldBachSolver::~GoldBachSolver(){}

bool GoldBachSolver::isPrime(int64_t num) {
  if (num <= 1) return false;
  if (num <= 3) return true;
  if (num % 2 == 0 || num % 3 == 0) return false;
  for (int64_t i = 5; i * i <= num; i += 6) {
    if (num % i == 0 || num % (i + 2) == 0) return false;
  }
  return true;
}

// std::vector<std::vector<int64_t>> GoldBachSolver::calculateSums
//   (std::vector<int64_t> numbers) {
//   std::vector<std::vector<int64_t>> results;
//   std::vector<int64_t> tempVector;
//   for (int64_t number : numbers) {
//     if (number > 5) {
//       if (number % 2 == 0) {  // Strong conjecture: sums of two primes
//         for (int64_t i = 2; i <= number / 2; ++i) {
//           for (int64_t j = i; j <= number / 2; ++j) {
//             if (isPrime(i) && isPrime(j)) {
//               if(i + j == number) {
//                 tempVector.push_back(i);
//                 tempVector.push_back(j);
//               }
//             }
//           }
//         }
//       } else {  // Weak conjecture: sums of three primes
//         for (int64_t i = 2; i <= number / 2; ++i) {
//           for (int64_t j = i; j <= number / 2; ++j) {
//             for (int64_t k = j; k <= number / 2; ++k) {
//               if (isPrime(i) && isPrime(j) && isPrime(k)) {
//                 if(i + j + k == number) {
//                   tempVector.push_back(i);
//                   tempVector.push_back(j);
//                   tempVector.push_back(k);
//                 }
//               }
//             }
//           }
//         }
//       }
//       results.push_back(tempVector);
//       tempVector = {};
//     }
//   }
//   return results;
// }

std::vector<std::vector<int64_t>> GoldBachSolver::calculateSums(std::vector<int64_t> numbers) {
    std::vector<std::vector<int64_t>> results;
    
    for (int64_t number : numbers) {
        std::vector<int64_t> tempVector;
        if (number > 5) {
            if (number % 2 == 0) {  // Conjetura fuerte: sumas de dos primos
                for (int64_t i = 2; i <= number / 2; ++i) {
                    if (isPrime(i) && isPrime(number - i)) {
                        tempVector.push_back(i);
                        tempVector.push_back(number - i);
                    }
                }
            } else {  // Conjetura débil: sumas de tres primos
                for (int64_t i = 2; i <= number; ++i) {
                    for (int64_t j = i; j <= number; ++j) {
                        int64_t k = number - i - j;
                        if (k >= j && isPrime(i) && isPrime(j) && isPrime(k)) {
                            tempVector.push_back(i);
                            tempVector.push_back(j);
                            tempVector.push_back(k);
                        }
                    }
                }
            }
        }
        results.push_back(tempVector);
    }
    return results;
}