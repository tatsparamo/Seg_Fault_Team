// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Isabella Rodriguez>

#ifndef FACTORDENADOR_H
#define FACTORDENADOR_H


#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cassert>

#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"
#include "FactSolver.hpp"

class FactOrdenador : public Assembler<DataforQueue_fact,
  std::vector<DataforQueue_fact>> {
 public:

  ///  Constructor
  FactOrdenador();

  ///  Destructor
  ~FactOrdenador();

  int run();
  // copiar los datos y pegarlos en el InputStruct
  void consume(DataforQueue_fact results);

  void addData(DataforQueue_fact& fact_package);
  bool checkKey(int64_t key);
 private:
  /// @brief Consumes from a queue until it reaches a stop condition
  //void consumeForever() override;

  int orderChecker(std::vector<DataforQueue_fact>& order);

  void orderFinisher(std::vector<DataforQueue_fact>& order);

  static bool sortFunction(DataforQueue_fact i, DataforQueue_fact j);

  std::unordered_map<int64_t, std::vector<DataforQueue_fact>> requests;
};

#endif  // FACTORDENADOR_H
