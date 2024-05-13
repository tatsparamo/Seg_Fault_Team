// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>

#ifndef MAINWEBAPP_HPP
#define MAINWEBAPP_HPP

#include "HttpApp.hpp"

/**
@brief A web application that serves as the homepage directing to other applications
*/
class MainWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(MainWebApp);

 public:
  /// Constructor
  MainWebApp();
  /// Destructor
  ~MainWebApp();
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
  /// Sends the homepage as HTTP response
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // MAINWEBAPP_HPP