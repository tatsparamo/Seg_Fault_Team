// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Isabella Rodriguez>

#ifndef FACTSOLVER_H
#define FACTSOLVER_H

#include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "Consumer.hpp"


typedef struct Data{
  /// @brief request
  HttpRequest httpRequest;
  /// @brief responses 
  HttpResponse httpResponse;

  public:
    ///@brief default constructor
    Data(HttpRequest request = HttpRequest(Socket())
    , HttpResponse response = HttpResponse(Socket()))
    : httpRequest(request), httpResponse(response) {}

    /// @brief operator overload to check stop condition
    inline bool operator==(const Data& other) const {
      return this->httpRequest == other.httpRequest
      && this->httpResponse == other.httpResponse;
    }
} Data_t;

typedef struct DataforQueue {
  std::vector<int64_t> sumsArray; // sumas
  std::string inputString;
  int64_t number = 0; // number
  int64_t index = 0; // índice
  int64_t id = 0; // id
  int64_t totalNums = 0; // total
  bool valid = false;
  HttpResponse httpResponse; // httpresponse
  HttpRequest httpRequest;

public:
  /// @brief Constructor por defecto
  DataforQueue() 
    : number(0), id(0), httpResponse(HttpResponse(Socket())), httpRequest(HttpRequest(Socket())) {}

  /// @brief Constructor con parámetros
  DataforQueue(int64_t number, int64_t id, 
               HttpResponse response = HttpResponse(Socket()), 
               HttpRequest request = HttpRequest(Socket()))
    : number(number), id(id), httpResponse(response), httpRequest(request) {}

  bool operator==(const DataforQueue& other) const {
    return id == other.id;
  }
} DataforQueue_t;

// CONSUMER/ ASSEMBLER
class FactSolver: public Consumer< DataforQueue_t> {

 public:
  int run() override;
  void consume(DataforQueue_t data) override;
  bool serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse);

  bool serveInvalidRequest(HttpResponse& httpResponse);
  std::vector<std::string> extractNumbers(HttpRequest& httpRequest,
    HttpResponse& httpResponse);
  
  std::string decodeURL(const std::string& url);

  std::pair<std::vector<int64_t>, std::vector<std::string>> 
  processNumbers(const std::vector<std::string>& numbers);

  std::string generateFactorizationHTML(
    const std::vector<std::pair<int64_t,
      std::vector<std::pair<int64_t, int>>>>& factResults);

  
};

#endif  // FACTSOLVER_H
