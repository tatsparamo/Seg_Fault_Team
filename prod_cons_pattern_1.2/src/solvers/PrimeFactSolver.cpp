// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>

// #include "PrimeFactSolver.hpp"
// #include <utility>
// #include <cmath>

// // Implementation of the method to factorize a number into its prime factors.
// std::vector<std::pair<int64_t, int>> PrimeFactSolver::factorize(int64_t n) {
//   std::vector<std::pair<int64_t, int>> factors;
//   if (n <= 1) return factors;  // Returns empty if n is 1 or less.

//   // Extract all factors of 2.
//   int count = 0;
//   while (n % 2 == 0) {
//     n /= 2;
//     count++;
//   }
//   if (count > 0) factors.push_back({2, count});

//   // Start checking from the first odd number.
//   for (int64_t i = 3; i * i <= n; i += 2) {
//     count = 0;
//     while (n % i == 0) {  // Extract all factors of i.
//       n /= i;
//       count++;
//     }
//     if (count > 0) factors.push_back({i, count});
//   }

//   // Add the last prime factor if it is greater than 2.
//   if (n > 2) factors.push_back({n, 1});
//   return factors;
// }

// // Implementation of the method to factorize a vector of numbers into their
// // prime factors.
// std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>>
// PrimeFactSolver::factorize_vector(const std::vector<int64_t>& numbers) {
//   std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>>
//       orderedResults;
//   for (int64_t number : numbers) {
//     auto factors = factorize(number);
//     orderedResults.push_back({number, factors});
//   }
//   return orderedResults;
// }


// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#include "PrimeFactSolver.hpp"
#include <utility>
#include <cmath>

// Implementation of the method to factorize a number into its prime factors.
std::vector<std::pair<int64_t, int>> PrimeFactSolver::factorize(int64_t n) {
  std::vector<std::pair<int64_t, int>> factors;
  if (n <= 1) return factors;  // Returns empty if n is 1 or less.

  // Extract all factors of 2.
  int count = 0;
  while (n % 2 == 0) {
    n /= 2;
    count++;
  }
  if (count > 0) factors.push_back({2, count});

  // Start checking from the first odd number.
  for (int64_t i = 3; i * i <= n; i += 2) {
    count = 0;
    while (n % i == 0) {  // Extract all factors of i.
      n /= i;
      count++;
    }
    if (count > 0) factors.push_back({i, count});
  }

  // Add the last prime factor if it is greater than 2.
  if (n > 2) factors.push_back({n, 1});
  return factors;
}

// Implementation of the method to factorize a single number and return the
// prime factors as a vector.
std::vector<std::pair<int64_t, int>> PrimeFactSolver::factorize_single_number(int64_t number) {
  return factorize(number);
}
