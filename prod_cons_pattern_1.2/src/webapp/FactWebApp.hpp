// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file FactWebApp.hpp
 * @brief Header file for the FactWebApp class, a web application that calculates prime factors.
 * @authors Andres Murillo, Tatiana Paramo,
 *          Giuliana Ortega, Isabella Rodriguez
 */

#ifndef FACTWEBAPP_HPP
#define FACTWEBAPP_HPP

#include <vector>
#include <string>
#include <utility>
#include "HttpApp.hpp"
#include "FactAnaUri.hpp"
#include "FactSolver.hpp"
#include "PrimeFactSolver.hpp"
#include "FactOrdenador.hpp"
#include "FactCreatorHtml.hpp"

/**
 * @brief A web application that calculates prime factors
 */
class FactWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(FactWebApp);

 public:

  FactAnaUri* anaUri;
  std::vector<FactSolver*> solvers;
  FactOrdenador * ordenador;
  FactCreatorHtml * creator;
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

  /**
   * @brief Serves the factorization request.
   * 
   * This method handles the HTTP request for factorization of numbers.
   * It extracts the numbers from the request, performs the factorization,
   * and generates an HTML response displaying the prime factorization results.
   * 
   * @param httpRequest The HTTP request object containing the request details.
   * @param httpResponse The HTTP response object to which the factorization results
   *                     will be sent.
   * @return true if the factorization request was successfully handled, false otherwise.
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
   * @brief Decode URL.
   * 
   * This method decodes a URL-encoded string.
   * 
   * @param url The URL-encoded string to decode.
   * @return The decoded string.
   */
  std::string decodeURL(const std::string& url);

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

  /**
   * @brief Process the extracted numbers.
   * 
   * This method converts the extracted numbers to integers and handles any errors.
   * 
   * @param numbers A vector of strings containing the extracted numbers.
   * @return A pair containing a vector of valid integers and a vector of error messages.
   */
  std::pair<std::vector<int64_t>, std::vector<std::string>>
    processNumbers(const std::vector<std::string>& numbers);

  /**
   * @brief Generate HTML for factorization results.
   * 
   * This method generates an HTML string displaying the prime factorization results.
   * 
   * @param factResults A vector of pairs containing the numbers and their factorization results.
   * @return A string containing the HTML representation of the results.
   */
  std::string generateFactorizationHTML(const std::vector<std::pair<int64_t,
    std::vector<std::pair<int64_t, int>>>>& factResults);

};

#endif  // FACTWEBAPP_HPP
