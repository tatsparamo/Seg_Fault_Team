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

void FactSolver::consume(DataforQueue_fact data) {
  std::cout << "FACT_SOLVER" << data.httpRequest.getURI() << std::endl;

  if (data.httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    if (data.valid) {
      std::cout << "FACT_SOLVER: Valid data with index: " << data.index << std::endl;
      this->generateResults(data);
    } else {
      std::cerr << "FACT_SOLVER: Invalid data received, skipping index: " << data.index << std::endl;
      this->produce(data); // Produce invalid data as is
    }
  }
}

std::pair<std::vector<int64_t>, std::vector<std::string>>
  FactSolver::processNumbers(const std::vector<std::string>& numbers) {
  std::vector<int64_t> validNumbers;
  std::vector<std::string> errorMessages;
  for (const auto& number : numbers) {
    try {
      int64_t numInt = std::stoll(number);
      if (numInt < 0) {
        errorMessages.push_back(number + ": INVALID INPUT");
      } else {
        // int64_t auxid = std::stoll(number);  // para agregar los numeros
        // DataforQueue_fact consumer(numInt, auxid);

        validNumbers.push_back(numInt);
      }
    } catch (std::exception& e) {
      errorMessages.push_back(number + ": INVALID INPUT");
    }
  }
  return {validNumbers, errorMessages};
}


void FactSolver::generateResults(DataforQueue_fact& data) {
  PrimeFactSolver prime;
  data.sumsArray = prime.factorize(data.number);
  this->produce(data);
}