// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#include "MainWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

MainWebApp::MainWebApp() {}

MainWebApp::~MainWebApp() {}

void MainWebApp::start() {}

void MainWebApp::stop() {}

bool MainWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse) {
  // Serve the homepage on a GET request to the root "/"
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // Unrecognized request
  return false;
}

bool MainWebApp::serveHomepage(HttpRequest& httpRequest,
                               HttpResponse& httpResponse) {
  (void)httpRequest;  // Avoid unused parameter warning

  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>Home</title>\n"
                      << "  <style>\n"
                      << "    body { \n"
                      << "      font-family: monospace;\n"
                      << "      background-color: #121212;\n"
                      << "      color: #FFFFFF;\n"
                      << "    }\n"
                      << "    button { \n"
                      << "      background-color: #333333;\n"
                      << "      color: #FFFFFF;\n"
                      << "      border: none;\n"
                      << "      padding: 10px 20px;\n"
                      << "      margin: 5px;\n"
                      << "      cursor: pointer;\n"
                      << "    }\n"
                      << "    button:hover { \n"
                      << "      background-color: #444444;\n"
                      << "    }\n"
                      << "  </style>\n"
                      << "  <h1>Welcome to the Segmentation Fault Project</h1>\n"
                      << "  <div>\n"
                      << "    <a href=\"/fact\" style=\"text-decoration: none;\">\n"
                      << "      <button type=\"button\">Prime Factorization</button>\n"
                      << "    </a>\n"
                      << "    <a href=\"/gold\" style=\"text-decoration: none;\">\n"
                      << "      <button type=\"button\">Goldbach Sums</button>\n"
                      << "    </a>\n"
                      << "  </div>\n"
                      << "</html>\n";

  return httpResponse.send();
}
