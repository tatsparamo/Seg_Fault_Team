// #include "GoldOrdenador.hpp"

// GoldOrdenador::GoldOrdenador() {
//   Queue<std::vector<DataforQueue_gold>>* order_queue
//     = new Queue<std::vector<DataforQueue_gold>>;
//   this->setProducingQueue(order_queue);
// }

// GoldOrdenador::~GoldOrdenador() {
//   delete this->producingQueue;
// }

// int GoldOrdenador::run() {
//   this->consumeForever();
//   return EXIT_SUCCESS;
// }

// void GoldOrdenador::consumeForever() {
//   assert(this->consumingQueue);
//     while (true) {
//       // Get the next data to consume, or block while queue is empty
//       const DataforQueue_gold& data = this->consumingQueue->dequeue();
//       // If data is the stop condition, stop the loop
//       if (data.index == -1) {
//         break;
//       }
//       // Process this data
//       this->consume(data);
//     }
// }

// void GoldOrdenador::consume(DataforQueue_gold results) {
//   int error = 0;
//   int64_t index = results.index;
//   try {
//     this->requests[index].push_back(results);
//   } catch (const std::out_of_range& error) {
//     std::vector<DataforQueue_gold> temp;
//     this->requests[index] = temp;
//     this->requests[index].push_back(results);
//   }
//   error = orderChecker(this->requests[index]);
//   if (error == EXIT_SUCCESS)
//     this->requests.erase(index);
// }

// int GoldOrdenador::orderChecker(std::vector<DataforQueue_gold>& order) {
//  // verificar si esta lleno
//   if ((int64_t)order.size() == order[0].totalNums) {
//     orderFinisher(order);
//     return EXIT_SUCCESS;
//   }
//   return EXIT_FAILURE;
// }

// void GoldOrdenador::orderFinisher(std::vector<DataforQueue_gold>& order) {
//   std::sort(order.begin(), order.end(), this->sortFunction);
//   this->produce(order);
// }

// bool GoldOrdenador::sortFunction(DataforQueue_gold i, DataforQueue_gold j) {
//   return (i.id < j.id);
// }
