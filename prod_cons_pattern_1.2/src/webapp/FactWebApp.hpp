// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
/**
 * @file FactWebApp.hpp
 * @brief Header file for the FactWebApp class, a web application that calculates prime factors.
 * 
 * This file contains the declaration of the FactWebApp class, which is a web application
 * designed to calculate the prime factors of a given number. It includes member variables
 * and functions necessary for handling HTTP requests, starting and stopping the application,
 * and interacting with various components such as URI analyzers, solvers, ordenadores, and HTML creators.
 * 
 * Authors: Andres Murillo, Tatiana Paramo, Isabella Rodriguez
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
#include "Structs.hpp"

/**
 * @brief A web application that calculates prime factors.
 * 
 * The FactWebApp class inherits from HttpApp and provides functionality for handling
 * HTTP requests to calculate prime factors. It utilizes various components such as
 * URI analyzers, solvers, ordenadores, and HTML creators to fulfill its purpose.
 */
class FactWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(FactWebApp);

 public:
  FactAnaUri* anaUri;  ///< Pointer to the URI analyzer
  std::vector<FactSolver*> solvers;  ///< Vector of pointers to solvers
  FactOrdenador* ordenador;  ///< Pointer to the ordenador
  FactCreatorHtml* creator;  ///< Pointer to the HTML creator

  /**
   * @brief Constructor for the FactWebApp class.
   * 
   * Initializes the FactWebApp object and sets up necessary components.
   */
  FactWebApp();

  /**
   * @brief Destructor for the FactWebApp class.
   * 
   * Cleans up resources used by the FactWebApp object.
   */
  ~FactWebApp();

  /**
   * @brief Called by the web server when the web server is started.
   * 
   * This function is overridden from the HttpApp class and is called
   * when the web server starts, allowing the web application to perform
   * any necessary initialization.
   */
  void start() override;

  /**
   * @brief Handles HTTP requests.
   * 
   * This function is overridden from the HttpApp class and handles incoming
   * HTTP requests. It processes the request and generates an appropriate
   * response.
   * 
   * @param httpRequest The incoming HTTP request.
   * @param httpResponse The outgoing HTTP response.
   * @return true If this application handled the request, false otherwise
   * and another chained application should handle it.
   */
  bool handleHttpRequest(HttpRequest& httpRequest,
                         HttpResponse& httpResponse) override;

  /**
   * @brief Called when the web server stops.
   * 
   * This function is overridden from the HttpApp class and is called
   * when the web server stops, allowing the web application to perform
   * any necessary cleanup and shutdown procedures.
   */
  void stop() override;
};

#endif  // FACTWEBAPP_HPP
