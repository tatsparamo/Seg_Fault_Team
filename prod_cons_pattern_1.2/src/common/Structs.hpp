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

#endif  // STRUCT_HPP