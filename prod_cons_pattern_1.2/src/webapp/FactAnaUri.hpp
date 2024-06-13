// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega
// Isabella Rodriguez>

#ifndef FACTANAURI_H
#define FACTANAURI_H

// #include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "FactSolver.hpp"
#include "NetworkAddress.hpp"

/**
 * @brief Base class for all web applications that can be registered with the
 * web server.
 *
 * FactAnaUri class handles the web application logic for processing and 
 * responding to HTTP requests related to factorization analysis. It inherits 
 * from the Assembler class and overrides methods to run the application, 
 * consume requests, serve the homepage, and perform factorization analysis.
 */
class FactAnaUri: public Assembler<reqRes_t, DataforQueue_fact> {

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

  void consumeForever() override;
  void analizeUris(HttpRequest& httpRequest, HttpResponse& httpResponse);
  std::string decodeURL(const std::string& url) ;
  std::vector<int64_t> extractNumbers(HttpRequest& httpRequest, HttpResponse& httpResponse) ;
  bool serveInvalidRequest(HttpResponse& httpResponse);


};

#endif  // FACTANAURI_H
