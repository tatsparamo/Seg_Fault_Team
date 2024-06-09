// #include "FactOrdenador.hpp"

// FactOrdenador::FactOrdenador() {
//   Queue<std::vector<DataforQueue>>* order_queue
//     = new Queue<std::vector<DataforQueue>>;
//   this->setProducingQueue(order_queue);
// }

// FactOrdenador::~FactOrdenador() {
//   delete this->producingQueue;
// }

// int FactOrdenador::run() {
//   this->consumeForever();
//   return EXIT_SUCCESS;
// }

// void FactOrdenador::consumeForever() {
//   assert(this->consumingQueue);
//     while (true) {
//       // Get the next data to consume, or block while queue is empty
//       const DataforQueue& data = this->consumingQueue->dequeue();
//       // If data is the stop condition, stop the loop
//       if (data.index == -1) {
//         break;
//       }
//       // Process this data
//       this->consume(data);
//     }
// }

// void FactOrdenador::consume(DataforQueue results) {
//   int error = 0;
//   int64_t index = results.index;
//   try {
//     this->requests[index].push_back(results);
//   } catch (const std::out_of_range& error) {
//     std::vector<DataforQueue> temp;
//     this->requests[index] = temp;
//     this->requests[index].push_back(results);
//   }
//   error = orderChecker(this->requests[index]);
//   if (error == EXIT_SUCCESS)
//     this->requests.erase(index);
// }

// int FactOrdenador::orderChecker(std::vector<DataforQueue>& order) {
//   if ((int64_t)order.size() == order[0].totalNums) {
//     orderFinisher(order);
//     return EXIT_SUCCESS;
//   }
//   return EXIT_FAILURE;
// }

// void FactOrdenador::orderFinisher(std::vector<DataforQueue>& order) {
//   std::sort(order.begin(), order.end(), this->sortFunction);
//   this->produce(order);
// }

// bool FactOrdenador::sortFunction(DataforQueue i, DataforQueue j) {
//   return (i.id < j.id);
// }
