// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#ifndef FACTANAURI_H
#define FACTANAURI_H

// #include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"

/**
 * @brief Base class for all web applications that can be registered with the
 * web server.
 *
 * FactAnaUri class handles the web application logic for processing and 
 * responding to HTTP requests related to factorization analysis. It inherits 
 * from the Assembler class and overrides methods to run the application, 
 * consume requests, serve the homepage, and perform factorization analysis.
 */
class FactAnaUri: public Assembler<reqRes_t, reqRes_t> {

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
   * @brief Serves the factorization analysis.
   *
   * This method processes factorization analysis requests, generating and 
   * sending the appropriate response based on the given parameters.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return A boolean indicating whether the response was successfully sent.
   */
  bool serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse);

 /**
   * @brief Serves an invalid request.
   * 
   * This method generates an HTML response for invalid HTTP requests.
   * 
   * @param httpResponse The HTTP response object to which the invalid request
   *                     response will be sent.
   * @return true if the invalid request response was successfully sent, false otherwise.
   */
  bool serveInvalidRequest(HttpResponse& httpResponse);

  /**
   * @brief Extract numbers from the HTTP request.
   * 
   * This method extracts and decodes the numbers from the request URI.
   * 
   * @param httpRequest The HTTP request object containing the request details.
   * @param httpResponse The HTTP response object to handle any errors.
   * @return A vector of strings containing the decoded numbers.
   */
  std::vector<std::string> extractNumbers(HttpRequest& httpRequest,
    HttpResponse& httpResponse);
std::string decodeURL(const std::string& url);

std::pair<std::vector<int64_t>, std::vector<std::string>> 
processNumbers(const std::vector<std::string>& numbers) ;



std::string generateFactorizationHTML(
    const std::vector<std::pair<int64_t,
      std::vector<std::pair<int64_t, int>>>>& factResults) ;
};

#endif  // FACTANAURI_H
