// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file MainWebApp.hpp
 * @brief Header file for the MainWebApp class, a web application that serves as the homepage
 * directing to other applications.
 * @authors Andres Murillo,
 *          Tatiana Paramo,
 *          Giuliana Ortega,
 *          Isabella Rodriguez
 */

#ifndef MAINWEBAPP_HPP
#define MAINWEBAPP_HPP

#include "HttpApp.hpp"

/**
 * @class MainWebApp
 * @brief A web application that serves as the homepage directing to other applications.
 */
class MainWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(MainWebApp);

 public:
  /**
   * @brief Constructor for MainWebApp.
   */
  MainWebApp();

  /**
   * @brief Destructor for MainWebApp.
   */
  ~MainWebApp();

  /**
   * @brief Called by the web server when the server is started.
   */
  void start() override;

  /**
   * @brief Handles HTTP requests.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise
   * and another chained application should handle it.
   */
  bool handleHttpRequest(HttpRequest& httpRequest,
                         HttpResponse& httpResponse) override;

  /**
   * @brief Called when the web server stops, allowing the web application
   * to clean up and finish as well.
   */
  void stop() override;

 protected:
  /**
   * @brief Sends the homepage as an HTTP response.
   * 
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If the homepage was served successfully, false otherwise.
   */
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // MAINWEBAPP_HPP
