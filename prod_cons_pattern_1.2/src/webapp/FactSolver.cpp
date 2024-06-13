// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega
// Isabella Rodriguez>
#include <iostream>
#include <algorithm>
#include <cassert>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric>
#include <utility>

#include "FactSolver.hpp"
#include "PrimeFactSolver.hpp"

int FactSolver::run() {
  consumeForever();
  return 0;
}

void FactSolver::consumeForever() {
  assert(this->consumingQueue);
  while (true) {
    // Get the next data to consume, or block while queue is empty
    const DataforQueue_fact &data = this->consumingQueue->dequeue();
    // If data is the stop condition, stop the loop
    if (data.active == 0) {
      break;
    }
    // Process this data
    consume(data);
  }
}

void FactSolver::consume(DataforQueue_fact data) {
  std::cout << "FACT_SOLVER" << data.httpRequest.getURI() << std::endl;

  if (data.httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    if (data.valid) {
      this->generateResults(data);
    } else {
      this->produce(data); // Produce invalid data as is
    }
  }
}

void FactSolver::generateResults(DataforQueue_fact& data) {
  PrimeFactSolver prime;
  data.sumsArray = prime.factorize(data.number);
  this->produce(data);
}