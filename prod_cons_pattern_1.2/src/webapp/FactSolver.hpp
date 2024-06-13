// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

/**
 * @file FactSolver.hpp
 * @brief Declares the FactSolver class that extends from Assembler.
 * 
 * @copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
 * Isabella Rodriguez>
 */

#ifndef FACTSOLVER_H
#define FACTSOLVER_H

#include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"

// CONSUMER/ ASSEMBLER

/**
 * @class FactSolver
 * @brief Class that handles the solving of factorization tasks.
 * 
 * This class inherits from Assembler and is responsible for consuming
 * and processing factorization data.
 */
class FactSolver : public Assembler<DataforQueue_fact, DataforQueue_fact> {
 public:
  /**
   * @brief Default constructor of the FactSolver class.
   */
  FactSolver() = default;

  /**
   * @brief Default destructor of the FactSolver class.
   */
  ~FactSolver() = default;

  /**
   * @brief Executes the factor solver logic in its own execution thread.
   * @return int Return value indicating the success or failure of the execution.
   */
  int run() override;

  /**
   * @brief Consumes the provided factorization data.
   * @param data Factorization data to be consumed.
   */
  void consume(DataforQueue_fact data) override;

  /**
   * @brief Generates results for the provided factorization data.
   * @param data Factorization data for which results are generated.
   */
  void generateResults(DataforQueue_fact& data);

  /**
   * @brief Consumes data from a queue until a stop condition is met.
   */
  void consumeForever() override;
};

#endif  // FACTSOLVER_H
