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

class GoldOrdenador : public Assembler<DataforQueue_gold,
  std::vector<DataforQueue_gold>> {
 public:

  ///  Constructor
  GoldOrdenador();

  ///  Destructor
  ~GoldOrdenador();

  int run();
  // copiar los datos y pegarlos en el InputStruct
  void consume(DataforQueue_gold results);
  void addData(DataforQueue_gold& fact_package);
  bool checkKey(int64_t key);
 
 private:
  /// @brief Consumes from a queue until it reaches a stop condition
  //void consumeForever() override;
  std::unordered_map<int64_t, std::vector<DataforQueue_gold>> requests;
};

#endif  // FACTORDENADOR_H
