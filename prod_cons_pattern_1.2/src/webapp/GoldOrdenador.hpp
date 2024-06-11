// // Copyright [2024] <Copyright Giuliana Ortega>

// #ifndef GOLDORDENADOR_H
// #define GOLDORDENADOR_H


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
// #include "GoldSolver.hpp"

// class GoldOrdenador : public Assembler<DataforQueue_gold,
//   std::vector<DataforQueue_gold>> {
//  public:

//   ///  Constructor
//   GoldOrdenador();

//   ///  Destructor
//   ~GoldOrdenador();

//   int run();
//   // copiar los datos y pegarlos en el InputStruct
//   void consume(DataforQueue_gold results);

//  private:
//   /// @brief Consumes from a queue until it reaches a stop condition
//   void consumeForever() override;

//   int orderChecker(std::vector<DataforQueue_gold>& order);

//   void orderFinisher(std::vector<DataforQueue_gold>& order);

//   static bool sortFunction(DataforQueue_gold i, DataforQueue_gold j);

//   std::map<int64_t, std::vector<DataforQueue_gold>> requests;
// };

// #endif  // FACTORDENADOR_H
