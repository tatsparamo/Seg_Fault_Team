// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>

// #include "GoldBachSolver.hpp"
// #include <iostream>
// #include <cmath>
// #include <sstream>
// #include <vector>
// #include <cstdint>

// // Constructor for GoldBachSolver
// GoldBachSolver::GoldBachSolver() {}

// // Destructor for GoldBachSolver
// GoldBachSolver::~GoldBachSolver() {}

// // Checks if a number is prime
// bool GoldBachSolver::isPrime(int64_t num) {
//   if (num <= 1) return false;
//   if (num <= 3) return true;
//   if (num % 2 == 0 || num % 3 == 0) return false;

//   // Check for prime by testing divisors from 5 to sqrt(num)
//   for (int64_t i = 5; i * i <= num; i += 6) {
//     if (num % i == 0 || num % (i + 2) == 0) return false;
//   }
//   return true;
// }

// // Calculates Goldbach sums for a list of numbers
// // std::vector<std::vector<int64_t>> GoldBachSolver::calculateSums(
// //     std::vector<int64_t> numbers) {
// //   std::vector<std::vector<int64_t>> results;

// //   // Loop through each number to find its Goldbach sums
// //   for (int64_t number : numbers) {
// //     std::vector<int64_t> tempVector;

// //     if (number > 5) {
// //       if (number % 2 == 0) {  // Strong Goldbach conjecture: sums of two primes
// //         for (int64_t i = 2; i <= number / 2; ++i) {
// //           if (isPrime(i) && isPrime(number - i)) {
// //             tempVector.push_back(i);
// //             tempVector.push_back(number - i);
// //           }
// //         }
// //       } else {  // Weak Goldbach conjecture: sums of three primes
// //         for (int64_t i = 2; i <= number; ++i) {
// //           for (int64_t j = i; j <= number; ++j) {
// //             int64_t k = number - i - j;
// //             if (k >= j && isPrime(i) && isPrime(j) && isPrime(k)) {
// //               tempVector.push_back(i);
// //               tempVector.push_back(j);
// //               tempVector.push_back(k);
// //             }
// //           }
// //         }
// //       }
// //     }

// //     // Add the results for the current number to the results vector
// //     results.push_back(tempVector);
// //   }

// //   return results;
// // }

// // Calculates Goldbach sums for a list of numbers
// std::vector<int64_t> GoldBachSolver::calculateSums(int64_t number) {
//   std::vector<int64_t> results;

//   if (number > 5) {
//     if (number % 2 == 0) {  // Strong Goldbach conjecture: sums of two primes
//       for (int64_t i = 2; i <= number / 2; ++i) {
//         if (isPrime(i) && isPrime(number - i)) {
//           results.push_back(i);
//           results.push_back(number - i);
//         }
//       }
//     } else {  // Weak Goldbach conjecture: sums of three primes
//       for (int64_t i = 2; i <= number; ++i) {
//         for (int64_t j = i; j <= number; ++j) {
//           int64_t k = number - i - j;
//           if (k >= j && isPrime(i) && isPrime(j) && isPrime(k)) {
//             results.push_back(i);
//             results.push_back(j);
//             results.push_back(k);
//           }
//         }
//       }
//     }
//   }

//   return results;
// }
