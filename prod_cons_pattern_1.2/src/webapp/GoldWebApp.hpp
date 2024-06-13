// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file GoldWebApp.hpp
 * @brief Header file for the GoldWebApp class, a web application that calculates Goldbach sums.
 * @authors Andres Murillo, Tatiana Paramo,
 *          Giuliana Ortega, Isabella Rodriguez
 */

#ifndef GOLDWEBAPP_HPP
#define GOLDWEBAPP_HPP

#include <vector>
#include <string>
#include <utility>
#include "HttpApp.hpp"
#include "GoldAnaUri.hpp"
#include "GoldSolver.hpp"
#include "GoldBachSolver.hpp"
#include "GoldOrdenador.hpp"
#include "GoldCreatorHtml.hpp"

/**
 * @brief A web application that calculates Goldbach sums.
 *
 * The GoldWebApp class integrates various components to handle HTTP requests
 * and process Goldbach sum calculations. It inherits from the HttpApp class
 * and overrides methods to start the application, handle requests, and stop
 * the application.
 */
class GoldWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(GoldWebApp);

 public:
  /**
   * @brief Pointer to the GoldAnaUri object responsible for analyzing URIs.
   */
  GoldAnaUri* anaUri;

  /**
   * @brief Vector of pointers to GoldSolver objects responsible for solving Goldbach sums.
   */
  std::vector<GoldSolver*> solvers;

  /**
   * @brief Pointer to the GoldOrdenador object responsible for organizing Goldbach sum data.
   */
  GoldOrdenador* ordenador;

  /**
   * @brief Pointer to the GoldCreatorHtml object responsible for generating HTML responses.
   */
  GoldCreatorHtml* creator;

  /**
   * @brief Constructor for GoldWebApp.
   *
   * Initializes the GoldWebApp instance and sets up necessary components.
   */
  GoldWebApp();

  /**
   * @brief Destructor for GoldWebApp.
   *
   * Cleans up resources used by the GoldWebApp instance.
   */
  ~GoldWebApp();

  /**
   * @brief Called by the web server when the server is started.
   *
   * This method is overridden from the HttpApp class and initializes
   * the components required to handle HTTP requests.
   */
  void start() override;

  /**
   * @brief Handles HTTP requests.
   *
   * This method overrides the handleHttpRequest method from the HttpApp class
   * and processes incoming HTTP requests, routing them to the appropriate handlers.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise.
   */
  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse&
    httpResponse) override;

  /**
   * @brief Called when the web server stops, allowing the web application to clean up and finish.
   *
   * This method is overridden from the HttpApp class and performs necessary
   * cleanup operations before the application stops.
   */
  void stop() override;
};

#endif  // GOLDWEBAPP_HPP
