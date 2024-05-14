// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>
#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric>
#include "FactWebApp.hpp"
#include "GoldWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

FactWebApp::FactWebApp() {
}

FactWebApp::~FactWebApp() {
}

void FactWebApp::start() {
  // TODO: Start producers, consumers, assemblers...
}

void FactWebApp::stop() {
  // TODO: Stop producers, consumers, assemblers...
}

bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  // If the home page was requested
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/fact") {
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "fact/" it's for this web app
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    return this->serveFactorization(httpRequest, httpResponse);
  }

  // Unrecognized request
  return false;
}

// Method that serves the homepage
bool FactWebApp::serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  (void)httpRequest;  // We don't use the httpRequest object directly

  // Set HTTP response metadata (headers)
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  std::string title = "Prime factorization";
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>body {font-family: monospace}</style>\n"
                      << "  <h1>" << title << "</h1>\n"
                      << "  <form method=\"get\" action=\"/fact/fact\">\n"
                      << "    <label for=\"numbers\">Numbers (comma separated)</label>\n"
                      << "    <input type=\"text\" name=\"numbers\" required/>\n"
                      << "    <button type=\"submit\">Factorize</button>\n"
                      << "  </form>\n"
                      << "</html>\n";

  // Send the response to the client (user agent)
  return httpResponse.send();
}

// Decode URL
std::string FactWebApp::decodeURL(const std::string& url) {
  std::string result;
  char ch;
  std::string::size_type i; 
  unsigned int ii;
  for (i = 0; i < url.length(); i++) {
    if (int(url[i]) == 37) {
      sscanf(url.substr(i + 1, 2).c_str(), "%x", &ii);
      ch = static_cast<char>(ii);
      result += ch;
      i = i + 2;
    } else if (url[i] == '+') {
      result += ' ';
    } else {
      result += url[i];
    }
  }
  return result;
}

// Extract numbers from the request
std::vector<std::string> FactWebApp::extractNumbers(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  std::smatch matches;
  std::vector<std::string> decodedNumbers;
  std::regex inQuery("^/fact/fact(/|\\?numbers=)(.*)$"); // Regex to extract numbers after "numbers="
  if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
    // Decode the URL-encoded numbers string
    std::string encodedNumbers = matches[2];
    std::string decodedString = decodeURL(encodedNumbers);
    std::istringstream iss(decodedString);
    std::string number;
    while (std::getline(iss, number, ',')) {
      decodedNumbers.push_back(number);
    }
  } else {
    // Handle invalid requests
    serveInvalidRequest(httpResponse);
  }
  return decodedNumbers;
}

// Process the numbers and handle errors
std::pair<std::vector<int64_t>, std::vector<std::string>> FactWebApp::processNumbers(const std::vector<std::string>& numbers) {
  std::vector<int64_t> validNumbers;
  std::vector<std::string> errorMessages;
  for (const auto& number : numbers) {
    try {
      int64_t numInt = std::stoll(number);
      if (numInt < 0) {
        errorMessages.push_back(number + ": INVALID INPUT");
      } else {
        validNumbers.push_back(numInt);
      }
    } catch (std::exception& e) {
      errorMessages.push_back(number + ": INVALID INPUT");
    }
  }
  return {validNumbers, errorMessages};
}

// Generate HTML for factorization results
std::string FactWebApp::generateFactorizationHTML(const std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>>& factResults) {
  std::string result;
  for (const auto& res : factResults) {
    result += "<div class=\"number\">" + std::to_string(res.first) + " = ";
    if (res.second.empty() || res.first <= 1) {
      result += "NA";
    } else {
      bool first = true;
      for (const auto& factor : res.second) {
        if (!first) result += " ";
        result += std::to_string(factor.first);
        if (factor.second > 1) result += "<sup>" + std::to_string(factor.second) + "</sup>";
        first = false;
      }
    }
    result += "</div><br>";
  }
  return result;
}

// Serve the factorization results
bool FactWebApp::serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  auto numbers = extractNumbers(httpRequest, httpResponse);
  auto [validNumbers, errorMessages] = processNumbers(numbers);

  // Perform factorization of all valid numbers
  PrimeFactSolver prime;
  auto factResults = prime.factorize_vector(validNumbers);

  // Set up the headers and title of the response page
  std::string title = "Prime Factorization Results";
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                      << "  <body>\n"
                      << "  <h1>" << title << "</h1>\n";

  // Generate and append factorization results HTML
  httpResponse.body() << generateFactorizationHTML(factResults);

  // Print error messages
  for (const auto& errorMessage : errorMessages) {
    httpResponse.body() << "<div class=\"number\">" << errorMessage << "</div><br>";
  }

  // Add a link to try another factorization
  httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
                      << "  </body>\n"
                      << "</html>\n";

  return httpResponse.send();
}

// Handle invalid requests
bool FactWebApp::serveInvalidRequest(HttpResponse& httpResponse) {
  std::string title = "Invalid request";
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
                      << "  <h1 class=\"err\">" << title << "</h1>\n"
                      << "  <p>Invalid request</p>\n"
                      << "  <hr><p><a href=\"/\">Back</a></p>\n"
                      << "</html>\n";
  return httpResponse.send();
}