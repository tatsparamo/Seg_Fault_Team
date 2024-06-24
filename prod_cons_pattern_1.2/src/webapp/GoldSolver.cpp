// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#include <iostream>
#include <algorithm>
#include <cassert>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric>
#include <utility>

#include "GoldSolver.hpp"
#include "GoldBachSolver.hpp"

int GoldSolver::run() {
  consumeForever();

  // TODO(you): enviar condiciones de parada

  return 0;
}

void GoldSolver::consumeForever() {
  assert(this->consumingQueue);
  while (true) {
    // Get the next data to consume, or block while queue is empty
    const DataforQueue_gold &data = this->consumingQueue->dequeue();
    // If data is the stop condition, stop the loop
    if (data.active == 0) {
      break;
    }
    // Process this data
    consume(data);
  }
}

void GoldSolver::consume(DataforQueue_gold data) {
  // If the request starts with "fact/" it's for this web app
  std::cout << "GOLD_SOLVER"<< data.httpRequest.getURI() << std::endl;

  if (data.httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
    if  (data.valid) {
      this->generateResults(data);
    }
  }
}

void GoldSolver::generateResults(DataforQueue_gold& data) {
  GoldBachSolver gold;
  data.sumsArray = gold.calculateSums(data.number);
  this->produce(data);
}
