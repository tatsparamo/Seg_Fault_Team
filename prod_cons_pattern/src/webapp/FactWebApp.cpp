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
  // TODO(you): Start producers, consumers, assemblers...
}

void FactWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
}

bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // If the home page was asked
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/fact") {
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "fact/" is for this web app
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    return this->serveFactorization(httpRequest, httpResponse);
  }

  // Unrecognized request
  return false;
}

// TODO(you): Fix code redundancy in the following methods

// Method that serves the homepage with modified form
bool FactWebApp::serveHomepage(HttpRequest& httpRequest, 
    HttpResponse& httpResponse) {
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

std::string decodeURL(const std::string &url) {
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

bool FactWebApp::serveFactorization(HttpRequest& httpRequest, 
    HttpResponse& httpResponse) {
    // Try to find the match with the regular expression to extract numbers
    PrimeFactSolver prime; 
    std::smatch matches;
    std::regex inQuery("^/fact/fact(/|\\?numbers=)(.*)$");
    if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
        // Extract encoded numbers from the URL
        std::string encodedNumbers = matches[2];
        // Decode the numbers
        std::string decodedNumbers = decodeURL(encodedNumbers);
        std::vector<int64_t> numbers;
        std::istringstream iss(decodedNumbers);
        std::string number;

        // Process each number extracted from the URL
        while (std::getline(iss, number, ',')) {
            try {
                // Try to convert the string to a 64-bit number and add it to the vector
                numbers.push_back(std::stoll(number));
            } catch (std::exception& e) {
                // Handle the exception for invalid inputs and continue with the next number
                httpResponse.body() << "<div class=\"number\">" << number << ": Invalid input</div><br>";
                continue;
            }
        }

        // Perform factorization of all numbers and get the results
        std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>> results = prime.factorize_vector(numbers);

        // Set up the headers and title of the response page
        std::string title = "Prime Factorization Results";
        httpResponse.setHeader("Server", "AttoServer v1.0");
        httpResponse.setHeader("Content-type", "text/html; charset=ascii");
        httpResponse.body() << "<!DOCTYPE html>\n"
                            << "<html lang=\"en\">\n"
                            << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                            << "  <body>\n"
                            << "  <h1>" << title << "</h1>\n";

        // Iterate over each result and form the HTML to display it
        for (const auto& result : results) {
            httpResponse.body() << "<div class=\"number\">" << result.first << " = ";
            // Check if the number is 1 or has no factors (is prime)
            if (result.second.empty() || result.first <= 1) {
                httpResponse.body() << "NA";
            } else {
                // Format the prime factors and their powers, separated by spaces
                bool first = true;
                for (const auto& factor : result.second) {
                    if (!first) httpResponse.body() << " ";
                    httpResponse.body() << factor.first;
                    if (factor.second > 1) httpResponse.body() << "<sup>" << factor.second << "</sup>";
                    first = false;
                }
            }
            httpResponse.body() << "</div><br>";
        }

        // Add a link to try another factorization
        httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
                            << "  </body>\n"
                            << "</html>\n";

        return httpResponse.send();
    } else {
        // Handle invalid requests
        return serveInvalidRequest(httpResponse);
    }
}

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
                      << "  <p>Invalid request </p>\n"
                      << "  <hr><p><a href=\"/\">Back</a></p>\n"
                      << "</html>\n";
  return httpResponse.send();
}