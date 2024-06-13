// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include <inttypes.h>
#include <vector>
#include <utility>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

/**
 * @brief Struct to encapsulate HTTP request and response.
 *
 * This struct stores HTTP requests and responses, and indicates whether
 * the request-response pair is active.
 */
typedef struct reqRes {
  /// @brief HTTP request
  HttpRequest httpRequest;
  /// @brief HTTP response
  HttpResponse httpResponse;
  /// @brief Indicates if the reqRes is active
  int64_t active = 1;

public:
  /**
   * @brief Default constructor
   *
   * Initializes a reqRes object with default HTTP request and response.
   *
   * @param request The HTTP request object (default: HttpRequest(Socket()))
   * @param response The HTTP response object (default: HttpResponse(Socket()))
   */
  reqRes(HttpRequest request = HttpRequest(Socket()), HttpResponse response =
    HttpResponse(Socket()))
    : httpRequest(request), httpResponse(response) {}

  /**
   * @brief Operator overload to check stop condition
   *
   * Checks if another reqRes object is equal to this one.
   *
   * @param other The other reqRes object to compare with.
   * @return true If the objects are equal, false otherwise.
   */
  inline bool operator==(const reqRes& other) const {
    return this->httpRequest == other.httpRequest && this->httpResponse ==
      other.httpResponse;
  }
} reqRes_t;

/**
 * @brief Struct to store data for processing Goldbach sums.
 *
 * This struct contains information about Goldbach sum calculations, including
 * the number to process, its index, ID, total number of inputs, validity, and
 * associated HTTP request and response objects.
 */
typedef struct DataforQueue {
  /// @brief Array of pairs representing the sums
  std::vector<std::pair<int64_t, int>> sumsArray;
  /// @brief Number to process
  int64_t number = 0;
  /// @brief Index of the number
  int64_t index = 0;
  /// @brief ID of the request
  int64_t id = 0;
  /// @brief Total number of inputs
  int64_t totalNums = 0;
  /// @brief Validity of the number
  bool valid = false;
  /// @brief HTTP response
  HttpResponse httpResponse;
  /// @brief HTTP request
  HttpRequest httpRequest;
  /// @brief Indicates if the DataforQueue is active
  int64_t active = 1;

public:
  /**
   * @brief Default constructor
   *
   * Initializes a DataforQueue object with default values.
   */
  DataforQueue()
    : number(0), id(0), httpResponse(HttpResponse(Socket())),
      httpRequest(HttpRequest(Socket())) {}

  /**
   * @brief Constructor with parameters
   *
   * Initializes a DataforQueue object with specified values.
   *
   * @param number The number to process.
   * @param id The ID of the request.
   * @param response The HTTP response object.
   * @param request The HTTP request object.
   */
  DataforQueue(int64_t number, int64_t id, const HttpResponse& response =
  HttpResponse(Socket()), const HttpRequest& request = HttpRequest(Socket()))
    : number(number), index(0), id(id), totalNums(0), valid(false),
    httpResponse(response), httpRequest(request), active(1) {}

  /**
   * @brief Operator overload to check equality
   *
   * Checks if another DataforQueue object is equal to this one.
   *
   * @param other The other DataforQueue object to compare with.
   * @return true If the objects are equal, false otherwise.
   */
  bool operator==(const DataforQueue& other) const {
    return sumsArray == other.sumsArray && number == other.number &&
    index == other.index && id == other.id && totalNums == other.totalNums
    && valid == other.valid && httpResponse == other.httpResponse &&
    httpRequest == other.httpRequest;
  }
} DataforQueue_fact;

/**
 * @brief Struct to store data for processing Goldbach sums with int64_t array.
 *
 * This struct contains information about Goldbach sum calculations, including
 * the number to process, its index, ID, total number of inputs, validity, and
 * associated HTTP request and response objects.
 */
typedef struct DataforQueueG {
  /// @brief Array of sums
  std::vector<int64_t> sumsArray;
  /// @brief Number to process
  int64_t number = 0;
  /// @brief Index of the number
  int64_t index = 0;
  /// @brief ID of the request
  int64_t id = 0;
  /// @brief Total number of inputs
  int64_t totalNums = 0;
  /// @brief Validity of the number
  bool valid = false;
  /// @brief HTTP response
  HttpResponse httpResponse;
  /// @brief HTTP request
  HttpRequest httpRequest;
  /// @brief Indicates if the DataforQueueG is active
  int64_t active = 1;

public:
  /**
   * @brief Default constructor
   *
   * Initializes a DataforQueueG object with default values.
   */
  DataforQueueG()
    : number(0), id(0), httpResponse(HttpResponse(Socket())),
      httpRequest(HttpRequest(Socket())) {}

  /**
   * @brief Constructor with parameters
   *
   * Initializes a DataforQueueG object with specified values.
   *
   * @param number The number to process.
   * @param id The ID of the request.
   * @param response The HTTP response object.
   * @param request The HTTP request object.
   */
  DataforQueueG(int64_t number, int64_t id, const HttpResponse& response =
    HttpResponse(Socket()), const HttpRequest& request = HttpRequest(Socket()))
    : number(number), index(0), id(id), totalNums(0), valid(false),
      httpResponse(response), httpRequest(request), active(1) {}

  /**
   * @brief Operator overload to check equality
   *
   * Checks if another DataforQueueG object is equal to this one.
   *
   * @param other The other DataforQueueG object to compare with.
   * @return true If the objects are equal, false otherwise.
   */
  bool operator==(const DataforQueueG& other) const {
    return sumsArray == other.sumsArray && number == other.number && index ==
      other.index && id == other.id && totalNums == other.totalNums && valid ==
      other.valid && httpResponse == other.httpResponse && httpRequest ==
      other.httpRequest;
  }
} DataforQueue_gold;

#endif  // STRUCTS_HPP
