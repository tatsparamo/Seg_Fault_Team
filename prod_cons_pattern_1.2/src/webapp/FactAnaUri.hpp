// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

/**
 * @file FactAnaUri.hpp
 * @brief Declares the FactAnaUri class that handles web application logic for factorization analysis.
 * 
 * @copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
 * Isabella Rodriguez>
 */

#ifndef FACTANAURI_H
#define FACTANAURI_H

#include <string>
#include <vector>
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "FactSolver.hpp"
#include "NetworkAddress.hpp"

/**
 * @class FactAnaUri
 * @brief Base class for all web applications that can be registered with the web server.
 * 
 * The FactAnaUri class handles the web application logic for processing and 
 * responding to HTTP requests related to factorization analysis. It inherits 
 * from the Assembler class and overrides methods to run the application, 
 * consume requests, serve the homepage, and perform factorization analysis.
 */
class FactAnaUri : public Assembler<reqRes_t, DataforQueue_fact> {
 public:
  /**
   * @brief Default constructor of the FactAnaUri class.
   */
  FactAnaUri() = default;

  /**
   * @brief Default destructor of the FactAnaUri class.
   */
  ~FactAnaUri() = default;

  /**
   * @brief Runs the web application.
   * 
   * This method overrides the run method from the Assembler class and 
   * starts the consuming process.
   * 
   * @return int An integer representing the status of the run process.
   */
  int run() override;

  /**
   * @brief Consumes incoming HTTP requests.
   * 
   * This method overrides the consume method from the Assembler class 
   * and processes incoming HTTP requests, routing them to the appropriate 
   * handler based on the request URI.
   * 
   * @param data The incoming request and response data structure.
   */
  void consume(reqRes_t data) override;

  /**
   * @brief Serves the homepage.
   * 
   * This method generates and sends the homepage HTML content in response 
   * to an HTTP GET request for the homepage URI.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return bool A boolean indicating whether the response was successfully sent.
   */
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Consumes data from a queue until a stop condition is met.
   */
  void consumeForever() override;

  /**
   * @brief Analyzes URIs in the HTTP request.
   * 
   * This method processes the URI from the HTTP request to determine the 
   * appropriate response.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   */
  void analizeUris(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Decodes a URL-encoded string.
   * 
   * This method converts a URL-encoded string into a decoded string.
   * 
   * @param url The URL-encoded string.
   * @return std::string The decoded string.
   */
  std::string decodeURL(const std::string& url);

  /**
   * @brief Extracts numbers from the HTTP request.
   * 
   * This method extracts a list of numbers from the HTTP request.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return std::vector<int64_t> A vector of extracted numbers.
   */
  std::vector<int64_t> extractNumbers(HttpRequest& httpRequest,
    HttpResponse& httpResponse);

  /**
   * @brief Serves an invalid request response.
   * 
   * This method generates and sends a response indicating that the request 
   * was invalid.
   * 
   * @param httpResponse The HTTP response object.
   * @return bool A boolean indicating whether the response was successfully sent.
   */
  bool serveInvalidRequest(HttpResponse& httpResponse);
};

#endif  // FACTANAURI_H
