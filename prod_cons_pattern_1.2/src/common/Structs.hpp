// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include <inttypes.h>
#include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"
// strcut para encapsular http response y request 

/// @brief stores reques and responses
typedef struct reqRes {
  /// @brief request
  HttpRequest httpRequest;
  /// @brief responses 
  HttpResponse httpResponse;
  /// @brief indicate if reqRes is active
  int64_t active= 1;

  public:
    ///@brief default constructor
    reqRes(HttpRequest request = HttpRequest(Socket())
    , HttpResponse response = HttpResponse(Socket()))
    : httpRequest(request), httpResponse(response) {}

    /// @brief operator overload to check stop condition
    inline bool operator==(const reqRes& other) const {
      return this->httpRequest == other.httpRequest
      && this->httpResponse == other.httpResponse;
    }
} reqRes_t;

typedef struct DataforQueue {
  std::vector<std::pair<int64_t, int>> sumsArray; // sumas
  //std::string inputString;
  int64_t number = 0; // number
  int64_t index = 0; // índice
  int64_t id = 0; // id
  int64_t totalNums = 0; // total
  bool valid = false;
  HttpResponse httpResponse; // httpresponse
  HttpRequest httpRequest;
  /// @brief indicate if reqRes is active
  int64_t active= 1;

public:
  /// @brief Constructor por defecto
  DataforQueue() 
    : number(0), id(0), httpResponse(HttpResponse(Socket()))
      , httpRequest(HttpRequest(Socket())) {}

  /// @brief Constructor con parámetros
   DataforQueue(int64_t number, int64_t id, 
               const HttpResponse& response = HttpResponse(Socket()), 
               const HttpRequest& request = HttpRequest(Socket()))
    : number(number), index(0), id(id), totalNums(0), valid(false), 
      httpResponse(response), httpRequest(request), active(1) {}

  bool operator==(const DataforQueue& other) const {
      return sumsArray == other.sumsArray &&
              number == other.number &&
              index == other.index &&
              id == other.id &&
              totalNums == other.totalNums &&
              valid == other.valid &&
              httpResponse == other.httpResponse &&
              httpRequest == other.httpRequest;
  }
} DataforQueue_fact;


typedef struct DataforQueueG {
  std::vector<int64_t> sumsArray; // sumas
  //std::string inputString;
  int64_t number = 0; // number
  int64_t index = 0; // índice
  int64_t id = 0; // id
  int64_t totalNums = 0; // total
  bool valid = false;
  HttpResponse httpResponse; // httpresponse
  HttpRequest httpRequest;
  /// @brief indicate if reqRes is active
  int64_t active= 1;

public:
  /// @brief Constructor por defecto
  DataforQueueG() 
    : number(0), id(0), httpResponse(HttpResponse(Socket())), httpRequest(HttpRequest(Socket())) {}

  /// @brief Constructor con parámetros
  DataforQueueG(int64_t number, int64_t id, 
               const HttpResponse& response = HttpResponse(Socket()), 
               const HttpRequest& request = HttpRequest(Socket()))
    : number(number), index(0), id(id), totalNums(0), valid(false), 
      httpResponse(response), httpRequest(request), active(1) {}

  bool operator==(const DataforQueueG& other) const {
      return sumsArray == other.sumsArray &&
              number == other.number &&
              index == other.index &&
              id == other.id &&
              totalNums == other.totalNums &&
              valid == other.valid &&
              httpResponse == other.httpResponse &&
              httpRequest == other.httpRequest;
  }
} DataforQueue_gold;

#endif  // STRUCT_HPP