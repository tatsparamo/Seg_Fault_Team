// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>
#ifndef FACTWEBAPP_HPP
#define FACTWEBAPP_HPP

#include "HttpApp.hpp"
#include "PrimeFactSolver.hpp"

/**
* @brief A web application that calculates prime factors
*/
class FactWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(FactWebApp);

 public:
  /// Constructor
  FactWebApp();
  /// Destructor
  ~FactWebApp();
  /// Called by the web server when the web server is started
  void start() override;
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it
  bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) override;
  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well
  void stop() override;

 protected:
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// Sends the homepage as HTTP response
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);
  /// Handle a HTTP request that starts with "/fact"
  /// @return true if the factorization was handled, false if it must be
  /// handled by another application
  /**
 * @brief Serves the factorization request.
 * 
 * This method handles the HTTP request for factorization of numbers. It extracts the numbers from the request,
 * performs the factorization, and generates an HTML response displaying the prime factorization results.
 * 
 * @param httpRequest The HTTP request object containing the request details.
 * @param httpResponse The HTTP response object to which the factorization results will be sent.
 * @return true if the factorization request was successfully handled, false otherwise.
 */
bool serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse);

/**
 * @brief Serves an invalid request.
 * 
 * This method generates an HTML response for invalid HTTP requests.
 * 
 * @param httpResponse The HTTP response object to which the invalid request response will be sent.
 * @return true if the invalid request response was successfully sent, false otherwise.
 */
bool serveInvalidRequest(HttpResponse& httpResponse);

/**
 * @brief Serves an invalid number.
 * 
 * This method generates an HTML response for invalid numbers encountered during factorization.
 * 
 * @param httpResponse The HTTP response object to which the invalid number response will be sent.
 * @param number The invalid number encountered during factorization.
 * @return true if the invalid number response was successfully sent, false otherwise.
 */
bool serveInvalidNumber(HttpResponse& httpResponse, const std::string& number);

};

#endif  // FACTWEBAPP_HPP