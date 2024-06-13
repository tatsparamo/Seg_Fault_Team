// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#ifndef GOLDORDENADOR_H
#define GOLDORDENADOR_H

#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cassert>
#include <iostream>

#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"
#include "GoldSolver.hpp"

/**
 * @brief GoldOrdenador class handles the processing and organization of Goldbach sum data.
 *
 * This class inherits from the Assembler class and overrides methods to run the 
 * execution thread, consume data, and manage Goldbach sum processing.
 */
class GoldOrdenador : public Assembler<DataforQueue_gold,
  std::vector<DataforQueue_gold>> {
 public:
  /**
   * @brief Constructor for the GoldOrdenador class.
   */
  GoldOrdenador();

  /**
   * @brief Destructor for the GoldOrdenador class.
   */
  ~GoldOrdenador();

  /**
   * @brief Executes the Goldbach sum logic in its own execution thread.
   *
   * This method overrides the run method from the Assembler class and starts 
   * the execution of the Goldbach sum logic.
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
   * @param results Goldbach sum data to be consumed.
   */
  void consume(DataforQueue_gold results) override;

  /**
   * @brief Adds data to the Goldbach sum processing queue.
   *
   * This method adds the provided Goldbach sum data package to the processing queue.
   *
   * @param fact_package Goldbach sum data package to be added.
   */
  void addData(DataforQueue_gold& fact_package);

  /**
   * @brief Checks if the given key is present in the requests map.
   *
   * This method checks if the specified key is present in the map of requests.
   *
   * @param key The key to be checked.
   * @return bool True if the key is present, false otherwise.
   */
  bool checkKey(int64_t key);

  /**
   * @brief Consumes data from a queue until a stop condition is met.
   *
   * This method overrides the consumeForever method from the Assembler class 
   * and continuously processes data from the queue until a stop condition is met.
   */
  void consumeForever() override;

 private:
  /**
   * @brief A map storing requests identified by their keys and associated with Goldbach sum data.
   *
   * This map maintains the relationship between request keys and their corresponding 
   * Goldbach sum data, allowing efficient access and management of multiple requests.
   */
  std::unordered_map<int64_t, std::vector<DataforQueue_gold>> requests;
};

#endif  // GOLDORDENADOR_H
