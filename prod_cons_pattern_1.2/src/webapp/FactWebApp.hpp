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

};

#endif  // FACTWEBAPP_HPP
