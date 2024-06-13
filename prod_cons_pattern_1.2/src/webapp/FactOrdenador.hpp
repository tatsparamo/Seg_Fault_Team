// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
/**
 * @file FactOrdenador.hpp
 * @brief Declares the FactOrdenador class that extends from Assembler.
 * 
 * @copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
 * Isabella Rodriguez>
 */

#ifndef FACTORDENADOR_H
#define FACTORDENADOR_H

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
#include "FactSolver.hpp"

/**
 * @class FactOrdenador
 * @brief Class that handles the organization and consumption of factorization data.
 * 
 * This class inherits from Assembler and is responsible for managing 
 * factorization data through a map and consuming this data as necessary.
 */
class FactOrdenador : public Assembler<DataforQueue_fact,
  std::vector<DataforQueue_fact>> {
 public:
  /**
   * @brief Constructor of the FactOrdenador class.
   */
  FactOrdenador();

  /**
   * @brief Destructor of the FactOrdenador class.
   */
  ~FactOrdenador();

  /**
   * @brief Main method to execute the logic of the factor organizer.
   * @return int Return value indicating the success or failure of the execution.
   */
  int run();

  /**
   * @brief Copies the data and pastes it into the InputStruct.
   * @param results Data to be consumed.
   */
  void consume(DataforQueue_fact results);

  /**
   * @brief Consumes data from a queue until a stop condition is met.
   */
  void consumeForever() override;

  /**
   * @brief Adds a data package to the request map.
   * @param fact_package Data package to be added.
   */
  void addData(DataforQueue_fact& fact_package);

  /**
   * @brief Checks if a key exists in the request map.
   * @param key Key to be checked.
   * @return true If the key exists in the map.
   * @return false If the key does not exist in the map.
   */
  bool checkKey(int64_t key);

 private:
  /**
   * @brief Map that stores requests based on a key.
   */
  std::unordered_map<int64_t, std::vector<DataforQueue_fact>> requests;
};

#endif  // FACTORDENADOR_H
