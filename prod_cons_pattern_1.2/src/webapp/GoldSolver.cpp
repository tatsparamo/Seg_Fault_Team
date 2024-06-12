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
  return 0;
}

void GoldSolver::consume(DataforQueue_gold data) {
  // If the request starts with "fact/" it's for this web app
  std::cout << "GOLD_SOLVER"<< data.httpRequest.getURI() << std::endl;

  if (data.httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
   // this->serveGoldbach(data.httpRequest, data.httpResponse, data);
    if(data.valid) {
      this->generateResults(data);
    }
  }
}

void GoldSolver::generateResults(DataforQueue_gold& data){
  GoldBachSolver gold;
  //DataforQueue_gold od;
  data.sumsArray = gold.calculateSums(data.number);
  this->produce(data);
}