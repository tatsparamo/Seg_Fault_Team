// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>
// /**
//  * @file PrimeFactSolver.hpp
//  * @authors Tatiana Paramo, Andres Murillo,
//  *          Giuliana Ortega, Isabella Rodriguez
//  * @brief Header file for the PrimeFactSolver class used to factorize numbers
//  * into their prime factors.
//  * 
//  * This file contains the declaration of the PrimeFactSolver class, which
//  * includes methods to factorize individual numbers and vectors of numbers into
//  * their prime factors.
//  */

// #include <vector>
// #include <utility>
// #include <cstdint>

// #ifndef PRIMEFACTSOLVER_H
// #define PRIMEFACTSOLVER_H

// /**
//  * @class PrimeFactSolver
//  * @brief A class to factorize numbers into their prime components.
//  * 
//  * This class provides methods to factorize a single integer or a vector of
//  * integers into their prime factors. Each factor is represented as a pair,
//  * where the first element is the prime number and the second is its power in
//  * the factorization.
//  */
// class PrimeFactSolver {
//  public:
//   /**
//    * @brief Default constructor.
//    */
//   PrimeFactSolver() = default;

//   /**
//    * @brief Default destructor.
//    */
//   ~PrimeFactSolver() = default;

//   /**
//    * @brief Factorizes a single integer into its prime factors.
//    * 
//    * @param n The integer to factorize.
//    * @return A vector of pairs, each pair contains a prime factor and its
//    * corresponding power.
//    */
//   std::vector<std::pair<int64_t, int>> factorize(int64_t n);

//   /**
//    * @brief Factorizes a vector of integers into their prime factors.
//    * 
//    * @param numbers The vector of integers to factorize.
//    * @return A vector of pairs; each pair contains the original integer and its
//    * vector of prime factors (each factor represented as a pair).
//    */
//   std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>>
//   factorize_vector(const std::vector<int64_t>& numbers);
// };

// #endif  // PRIMEFACTSOLVER_H


// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file PrimeFactSolver.hpp
 * @authors Tatiana Paramo, Andres Murillo,
 *          Giuliana Ortega, Isabella Rodriguez
 * @brief Header file for the PrimeFactSolver class used to factorize numbers
 * into their prime factors.
 * 
 * This file contains the declaration of the PrimeFactSolver class, which
 * includes methods to factorize individual numbers into their prime factors.
 */

#include <vector>
#include <utility>
#include <cstdint>

#ifndef PRIMEFACTSOLVER_H
#define PRIMEFACTSOLVER_H

/**
 * @class PrimeFactSolver
 * @brief A class to factorize numbers into their prime components.
 * 
 * This class provides methods to factorize a single integer into its prime factors.
 * Each factor is represented as a pair, where the first element is the prime 
 * number and the second is its power in the factorization.
 */
class PrimeFactSolver {
 public:
  /**
   * @brief Default constructor.
   */
  PrimeFactSolver() = default;

  /**
   * @brief Default destructor.
   */
  ~PrimeFactSolver() = default;

  /**
   * @brief Factorizes a single integer into its prime factors.
   * 
   * @param n The integer to factorize.
   * @return A vector of pairs, each pair contains a prime factor and its
   * corresponding power.
   */
  std::vector<std::pair<int64_t, int>> factorize(int64_t n);

  /**
   * @brief Factorizes a single integer and returns its prime factors.
   * 
   * @param number The integer to factorize.
   * @return A vector of pairs, each pair contains a prime factor and its
   * corresponding power.
   */
  std::vector<std::pair<int64_t, int>> factorize_single_number(int64_t number);
};

#endif  // PRIMEFACTSOLVER_H


