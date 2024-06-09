// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Isabella Rodriguez>

// #ifndef FACTORDENADOR_H
// #define FACTORDENADOR_H


// #include <map>
// #include <vector>
// #include <algorithm>
// #include <cassert>

// #include "Queue.hpp"
// #include "HttpResponse.hpp"
// #include "HttpRequest.hpp"
// #include "Structs.hpp"
// #include "Assembler.hpp"
// #include "Consumer.hpp"
// #include "FactSolver.hpp"



// class FactOrdenador : public Assembler<DataforQueue,
//   std::vector<DataforQueue>> {
//  public:

//   ///  Constructor
//   FactOrdenador();

//   ///  Destructor
//   ~FactOrdenador();

//   int run();
//   // copiar los datos y pegarlos en el InputStruct
//   void consume(DataforQueue_t results);

//  private:
//   /// @brief Consumes from a queue until it reaches a stop condition
//   void consumeForever() override;

//   int orderChecker(std::vector<DataforQueue>& order);

//   void orderFinisher(std::vector<DataforQueue>& order);

//   static bool sortFunction(DataforQueue i, DataforQueue j);

//   std::map<int64_t, std::vector<DataforQueue>> requests;
// };


// #endif  // FACTORDENADOR_H
