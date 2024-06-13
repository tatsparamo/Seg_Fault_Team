// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#ifndef GOLDSOLVER_H
#define GOLDSOLVER_H

#include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"

/**
 * @brief GoldSolver class handles the solving of Goldbach sum problems.
 *
 * This class inherits from the Assembler class and overrides methods to run the 
 * execution thread, consume data, and generate results for Goldbach sums.
 */
class GoldSolver : public Assembler<DataforQueue_gold, DataforQueue_gold> {
 public:
  /**
   * @brief Executes the Goldbach sum solver logic in its own execution thread.
   *
   * This method overrides the run method from the Assembler class and starts 
   * the execution of the Goldbach sum solving logic.
   *
   * @return int Return value indicating the success or failure of the execution.
   */
  int run() override;

  /**
   * @brief Consumes the provided Goldbach sum data.
   *
   * This method overrides the consume method from the Assembler class and 
   * processes the provided Goldbach sum data.
   *
   * @param data Goldbach sum data to be consumed.
   */
  void consume(DataforQueue_gold data) override;

  /**
   * @brief Generates results for the provided Goldbach sum data.
   *
   * This method generates results for the Goldbach sum data, performing the 
   * necessary calculations and updating the data structure with the results.
   *
   * @param data Goldbach sum data for which results are generated.
   */
  void generateResults(DataforQueue_gold& data);

  /**
   * @brief Consumes data from a queue until a stop condition is met.
   *
   * This method overrides the consumeForever method from the Assembler class 
   * and continuously processes data from the queue until a stop condition is met.
   */
  void consumeForever() override;
};

#endif  // GOLDSOLVER_H
