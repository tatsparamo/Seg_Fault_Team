#include "FactOrdenador.hpp"
#include <iostream>

FactOrdenador::FactOrdenador() {
//   Queue<std::vector<DataforQueue_fact>>* order_queue
//     = new Queue<std::vector<DataforQueue_fact>>;
//   this->setProducingQueue(order_queue);
}

FactOrdenador::~FactOrdenador() {
  delete this->producingQueue;
}

int FactOrdenador::run() {
  this->consumeForever();
  return EXIT_SUCCESS;
}

// void FactOrdenador::consumeForever() {
//   assert(this->consumingQueue);
//     while (true) {
//       // Get the next data to consume, or block while queue is empty
//       const DataforQueue_fact& data = this->consumingQueue->dequeue();
//       // If data is the stop condition, stop the loop
//       if (data.index == -1) {
//         break;
//       }
//       // Process this data
//       this->consume(data);
//     }
// }

void FactOrdenador::consume(DataforQueue_fact data) {
  //int error = 0;
  std::cout<<"FACT_ORDENADOR"<< std::endl;

  if(checkKey(data.id)) {
    addData(data);
  }else {
    
    std::vector<DataforQueue_fact> newVector;
    newVector.resize(data.totalNums);
    for (int64_t index = 0; index < data.totalNums; ++index) {
      newVector[index].totalNums = 0;
    }
    newVector[data.index] == data;
    this->requests[data.id] = newVector;
  }
  for (int64_t index = 0; index < data.totalNums; ++index) {
    if (this->requests[data.id][index].totalNums == 0) {
      return;
    }
  }
  this->produce(this->requests[data.id]);
}

// int FactOrdenador::orderChecker(std::vector<DataforQueue_fact>& order) {
//  // verificar si esta lleno
//   if ((int64_t)order.size() == order[0].totalNums) {
//     orderFinisher(order);
//     return EXIT_SUCCESS;
//   }
//   return EXIT_FAILURE;
// }

// void FactOrdenador::orderFinisher(std::vector<DataforQueue_fact>& order) {
//   std::sort(order.begin(), order.end(), this->sortFunction);
//   std::cout << "FACT_ORDENADOR: Producing sorted data" << std::endl;
//   this->produce(order);
// }

// bool FactOrdenador::sortFunction(DataforQueue_fact i, DataforQueue_fact j) {
//   return (i.id < j.id);
// }


void FactOrdenador::addData(DataforQueue_fact& data) {
  this->requests[data.id][data.index] = data;
}

// Método para verificar si una clave está presente en el mapa
bool FactOrdenador::checkKey(int64_t key) {
  // Verificar si la clave no está en el mapa usando find
  auto keyAux = this->requests.find(key);
  if (keyAux == this->requests.end()) {
      return false;
  }
  return true;
}