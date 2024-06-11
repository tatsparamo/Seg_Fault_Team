#include "FactOrdenador.hpp"
#include <iostream>

FactOrdenador::FactOrdenador() {}

FactOrdenador::~FactOrdenador() {
  delete this->producingQueue;
}

int FactOrdenador::run() {
  this->consumeForever();
  return EXIT_SUCCESS;
}

void FactOrdenador::consume(DataforQueue_fact data) {
  std::cout << "FACT_ORDENADOR: Consumiendo datos con ID: " << data.id <<
    " y índice: " << data.index << std::endl;

  if (checkKey(data.id)) {
    addData(data);
  } else {
    std::vector<DataforQueue_fact> newVector(data.totalNums);
    for (int64_t index = 0; index < data.totalNums; ++index) {
      newVector[index].totalNums = 0;
    }
    newVector[data.index] = data;
    this->requests[data.id] = newVector;
  }

  bool allDataReceived = true;
  for (int64_t index = 0; index < data.totalNums; ++index) {
    if (this->requests[data.id][index].totalNums == 0) {
      allDataReceived = false;
      break;
    }
  }

  if (allDataReceived) {
    std::cout << "FACT_ORDENADOR: Produciendo datos ordenados para ID: " <<
      data.id << std::endl;
    this->produce(this->requests[data.id]);
    this->requests.erase(data.id);
  }
}

void FactOrdenador::addData(DataforQueue_fact& data) {
  this->requests[data.id][data.index] = data;
}

bool FactOrdenador::checkKey(int64_t key) {
  return this->requests.find(key) != this->requests.end();
}
