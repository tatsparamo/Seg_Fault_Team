// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>
// /**
//  * @file GoldBachSolver.hpp
//  * @authors Tatiana Paramo, Andres Murillo,
//  *          Giuliana Ortega, Isabella Rodriguez
//  * @brief Defines the GoldBachSolver class for solving Goldbach's conjecture.
//  */

// #ifndef GOLDBACHSOLVER_H
// #define GOLDBACHSOLVER_H

// #include <vector>
// #include <cstdint>

// /**
//  * @class GoldBachSolver
//  * @brief A class for solving Goldbach's conjecture.
//  */
// class GoldBachSolver {
//  protected:
//   /// Vector to store the results
//   std::vector<int64_t> resultVector;

//  public:
//   /**
//    * @brief Constructor for GoldBachSolver.
//    */
//   GoldBachSolver();

//   /**
//    * @brief Destructor for GoldBachSolver.
//    */
//   ~GoldBachSolver();

//   /**
//    * @brief Check if a number is prime.
//    * @param num The number to check.
//    * @return True if the number is prime, false otherwise.
//    */
//   bool isPrime(int64_t num);

//   /**
//    * @brief Calculate the sums of prime numbers for each given number.
//    * @param numbers The vector of numbers to calculate the sums for.
//    * @return A vector of vectors containing the sums for each number.
//    */
//   std::vector<int64_t> GoldBachSolver::calculateSums(int64_t number);
// };

// #endif  // GOLDBACHSOLVER_H
