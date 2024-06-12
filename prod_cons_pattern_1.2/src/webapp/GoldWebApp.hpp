// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file GoldWebApp.hpp
 * @brief Header file for the FactWebApp class, a web application that calculates prime factors.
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
 */
class GoldWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(GoldWebApp);

 public:
  GoldAnaUri* anaUri;
  std::vector<GoldSolver*> solvers;
  GoldOrdenador * ordenador;
  GoldCreatorHtml * creator;
  /// Instance of GoldBachSolver to calculate Goldbach sums
  // GoldBachSolver goldbachObj;
  /**
   * @brief Constructor for GoldWebApp.
   */
  GoldWebApp();

  /**
   * @brief Destructor for GoldWebApp.
   */
  ~GoldWebApp();

  /**
   * @brief Called by the web server when the server is started.
   */
  void start() override;

  /**
   * @brief Handles HTTP requests.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise.
   */
  bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) override;

  /**
   * @brief Called when the web server stops, allowing the web application to clean up and finish.
   */
  void stop() override;
  
};

#endif  // GOLDWEBAPP_HPP
