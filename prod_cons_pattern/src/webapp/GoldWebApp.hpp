// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>

#ifndef GOLDWEBAPP_HPP
#define GOLDWEBAPP_HPP

#include "HttpApp.hpp"
#include "GoldBachSolver.hpp"
#include "GoldWebApp.hpp"
#include "FactWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

/**
@brief A web application that calculates goldbach sums
*/
class GoldWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(GoldWebApp);

 public:
  /// Constructor
  GoldWebApp();
  /// Destructor
  ~GoldWebApp();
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
  /// Handle a HTTP request that starts with "/Gold"
  /// @return true if the Goldorization was handled, false if it must be
  /// handled by another application
  bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse);
  /// @brief * This method sets up an HTTP response with an error message for 
  /// invalid requests related to the Goldbach conjecture. It provides a link to 
  /// go back to the home page.
  /// @param httpResponse The HTTP response object.
  /// @return true if the response is sent successfully, false otherwise.
  bool serveGoldInvalidRequest(HttpResponse& httpResponse);
  std::string goldExtractNumbers(HttpRequest& httpRequest, 
    HttpResponse& httpResponse);
  std::vector<std::vector<int64_t>> calculateGoldbach(std::vector<int64_t> numbers);
  void printGoldbach(std::vector<std::vector<int64_t>> 
    goldbachResults, std::vector<int64_t> numbers, HttpResponse& httpResponse);
  GoldBachSolver goldbachObj;
};

#endif  // GOLDWEBAPP_HPP