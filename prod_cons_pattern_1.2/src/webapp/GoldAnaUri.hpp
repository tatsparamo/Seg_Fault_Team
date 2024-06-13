// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#ifndef GOLDANAURI_H
#define GOLDANAURI_H

#include <vector>
#include <string>

#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "GoldSolver.hpp"
#include "NetworkAddress.hpp"

/**
 * @brief Base class for all web applications that can be registered with the
 * web server.
 *
 * GoldAnaUri class handles the web application logic for processing and 
 * responding to HTTP requests related to gold analysis. It inherits from 
 * the Assembler class and overrides methods to run the application, 
 * consume requests, and serve the homepage.
 */
class GoldAnaUri: public Assembler<reqRes_t, DataforQueue_gold> {
 public:
  /**
   * @brief Runs the web application.
   *
   * This method overrides the run method from the Assembler class and 
   * starts the consuming process.
   *
   * @return An integer representing the status of the run process.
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
   * @brief Consumes data from a queue until a stop condition is met.
   */
  void consumeForever() override;

  /**
   * @brief Serves the homepage.
   *
   * This method generates and sends the homepage HTML content in response 
   * to an HTTP GET request for the homepage URI.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return A boolean indicating whether the response was successfully sent.
   */
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Extracts numbers from an HTTP request.
   *
   * This method parses the URI of an HTTP request to extract a list of 
   * numbers, which are expected to be comma-separated values following 
   * the "numbers=" query parameter.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return A vector of extracted numbers.
   */
  std::vector<int64_t> extractNumbers(HttpRequest& httpRequest,
    HttpResponse& httpResponse);

  /**
   * @brief Analyzes URIs to process Goldbach sums requests.
   *
   * This method processes URIs starting with "/gold/gold" to handle requests 
   * for calculating Goldbach sums, extracting the necessary numbers and 
   * enqueueing tasks for processing.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   */
  void analizeUris(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Decodes a URL-encoded string.
   *
   * This method decodes a URL-encoded string, converting percent-encoded 
   * characters back to their original representation.
   *
   * @param url The URL-encoded string.
   * @return The decoded string.
   */
  std::string decodeURL(const std::string& url);

  /**
   * @brief Serves an invalid request response.
   *
   * This method generates and sends an HTML response for invalid requests, 
   * indicating that the request was not understood or processed correctly.
   *
   * @param httpResponse The HTTP response object.
   * @return A boolean indicating whether the response was successfully sent.
   */
  bool serveInvalidRequest(HttpResponse& httpResponse);
};

#endif  // GOLDANAURI_H
