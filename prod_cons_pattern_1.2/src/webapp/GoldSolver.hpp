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
#include "Structs.hpp"

// CONSUMER/ ASSEMBLER
class GoldSolver: public Assembler< DataforQueue_gold, DataforQueue_gold> {

 public:
  int run() override;
  void consume(DataforQueue_gold data) override;
  void generateResults(DataforQueue_gold& data);
};

#endif  // FACTSOLVER_H
