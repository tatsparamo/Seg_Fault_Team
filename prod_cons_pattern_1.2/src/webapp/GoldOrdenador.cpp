// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#include "GoldOrdenador.hpp"

GoldOrdenador::GoldOrdenador() {
}

GoldOrdenador::~GoldOrdenador() {
}

int GoldOrdenador::run() {
  this->consumeForever();
  return EXIT_SUCCESS;
}


void GoldOrdenador::consume(DataforQueue_gold data) {
  std::cout << "GOLD_ORDENADOR: Consumiendo datos con ID: " << data.id <<
    " y índice: " << data.index << std::endl;

  if (checkKey(data.id)) {
    addData(data);
  } else {
    std::vector<DataforQueue_gold> newVector(data.totalNums);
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
    this->produce(this->requests[data.id]);
    this->requests.erase(data.id);
  }
}

void GoldOrdenador::addData(DataforQueue_gold& data) {
  this->requests[data.id][data.index] = data;
}

bool GoldOrdenador::checkKey(int64_t key) {
  return this->requests.find(key) != this->requests.end();
}
