// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega
// Isabella Rodriguez>

#ifndef FACTSOLVER_H
#define FACTSOLVER_H

#include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"
#include "Structs.hpp"

// CONSUMER/ ASSEMBLER
class FactSolver: public Assembler< DataforQueue_fact, DataforQueue_fact> {

 public:
  int run() override;
  void consume(DataforQueue_fact data) override;
  void generateResults(DataforQueue_fact& data);
  void consumeForever() override;
  
};

#endif  // FACTSOLVER_H
