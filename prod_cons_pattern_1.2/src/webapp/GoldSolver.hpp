// // Copyright [2024] <Copyright Giuliana Ortega>

// #ifndef GOLDSOLVER_H
// #define GOLDSOLVER_H

// #include "Socket.hpp"
// #include "Queue.hpp"
// #include "HttpResponse.hpp"
// #include "HttpRequest.hpp"
// #include "Structs.hpp"
// #include "Assembler.hpp"
// #include "Consumer.hpp"


// typedef struct Data{
//   /// @brief request
//   HttpRequest httpRequest;
//   /// @brief responses 
//   HttpResponse httpResponse;

//   public:
//     ///@brief default constructor
//     Data(HttpRequest request = HttpRequest(Socket())
//     , HttpResponse response = HttpResponse(Socket()))
//     : httpRequest(request), httpResponse(response) {}

//     /// @brief operator overload to check stop condition
//     inline bool operator==(const Data& other) const {
//       return this->httpRequest == other.httpRequest
//       && this->httpResponse == other.httpResponse;
//     }
// } Data_t;

// typedef struct DataforQueue {
//   std::vector<int64_t> sumsArray; // sumas
//   //std::string inputString;
//   int64_t number = 0; // number
//   int64_t index = 0; // índice
//   int64_t id = 0; // id
//   int64_t totalNums = 0; // total
//   bool valid = false;
//   HttpResponse httpResponse; // httpresponse
//   HttpRequest httpRequest;

// public:
//   /// @brief Constructor por defecto
//   DataforQueue() 
//     : number(0), id(0), httpResponse(HttpResponse(Socket())), httpRequest(HttpRequest(Socket())) {}

//   /// @brief Constructor con parámetros
//   DataforQueue(int64_t number, int64_t id, 
//                HttpResponse response = HttpResponse(Socket()), 
//                HttpRequest request = HttpRequest(Socket()))
//     : number(number), id(id), httpResponse(response), httpRequest(request) {}

//   bool operator==(const DataforQueue& other) const {
//       return sumsArray == other.sumsArray &&
//               number == other.number &&
//               index == other.index &&
//               id == other.id &&
//               totalNums == other.totalNums &&
//               valid == other.valid &&
//               httpResponse == other.httpResponse &&
//               httpRequest == other.httpRequest;
//   }
// } DataforQueue_gold;

// // CONSUMER/ ASSEMBLER
// class GoldSolver: public Assembler< DataforQueue_gold, DataforQueue_gold> {

//  public:
//   int run() override;
//   void consume(DataforQueue_gold data) override;
//   bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse
//   ,DataforQueue_gold data);

//   std::pair<std::vector<int64_t>, std::vector<std::string>> 
//   processNumbers(const std::vector<std::string>& numbers);

//   std::string generateFactorizationHTML(
//     const std::vector<std::pair<int64_t,
//       std::vector<std::pair<int64_t, int>>>>& factResults);

// void generateResults(DataforQueue_gold& data);
  
// };

// #endif  // FACTSOLVER_H
