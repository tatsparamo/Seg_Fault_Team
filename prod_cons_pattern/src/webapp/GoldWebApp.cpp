// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric> 
#include "GoldWebApp.hpp"



GoldWebApp::GoldWebApp() {}

GoldWebApp::~GoldWebApp() {}

void GoldWebApp::start() {
  // TODO(you): Start producers, consumers, assemblers...
}

void GoldWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
}

bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // If the home page was asked
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/gold") {
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "Gold/" is for this web app
  if (httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
    return this->serveGoldbach(httpRequest, httpResponse);
  }

  // Unrecognized request
  return false;
}


// TODO(you): Fix code redundancy in the following methods

bool GoldWebApp::serveHomepage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  // TODO: input type = text
  std::string title = "Goldbach Sums";
    httpResponse.body() << "<!DOCTYPE html>\n"
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace}</style>\n"
        << "  <h1>" << title << "</h1>\n"
        << "  <form method=\"get\" action=\"/gold/gold\">\n"
        << "    <label for=\"numbers\">Numbers (comma separated):</label>\n"
        << "    <input type=\"text\" name=\"numbers\" required/>\n"  
        << "    <button type=\"submit\">Calculate Goldbach Sums</button>\n"
        << "  </form>\n"
        << "</html>\n";

  // Send the response to the client (user agent)
  return httpResponse.send();
}

std::string goldDecodeURL(const std::string &url) {
    std::string result;
    char ch;
    std::string::size_type i; // Change type of i to std::string::size_type
    unsigned int ii; // Change type of ii to unsigned int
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

bool GoldWebApp::serveGoldbach(HttpRequest& httpRequest, 
    HttpResponse& httpResponse) {
    // Check if URI matches expected pattern for Goldbach numbers input
    std::smatch matches;
    std::regex inQuery("^/gold/gold\\?numbers=(.*)$"); // Regex to extract numbers after "numbers="

    if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
        // Decode the URL-encoded numbers string
        std::string encodedNumbers = matches[1];
        std::string decodedNumbers = goldDecodeURL(encodedNumbers);

        std::vector<int64_t> numbers;
        std::istringstream iss(decodedNumbers);
        std::string number;

        // Set up HTTP response header
        std::string title = "Goldbach Conjecture Results";
        httpResponse.setHeader("Server", "AttoServer v1.0");
        httpResponse.setHeader("Content-type", "text/html; charset=ascii");
        httpResponse.body() << "<!DOCTYPE html>\n"
                            << "<html lang=\"en\">\n"
                            << "<head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                            << "<body>\n"
                            << "<h1>" << title << "</h1>\n";

        // Process each number provided in the query
        while (std::getline(iss, number, ',')) {
            try {
                int64_t num = std::stoll(number);  // Convert string to int64_t

                // Handle numbers ≤ 5 with output "NA"
                if (std::abs(num) <= 5) {
                    httpResponse.body() << "<p>" << number << ": NA</p>\n";
                } else {
                    // Calculate Goldbach sums using absolute value
                    std::vector<int64_t> numVec = {std::abs(num)};
                    std::vector<std::vector<int64_t>> goldbachResults = this->goldbachObj.calculateSums(numVec);

                    // Display the number of sums found
                    httpResponse.body() << "<p>" << number << ": " << goldbachResults.size() << " sums";
                    
                    // For negative numbers or if there are results, display them
                    if (num < 0 && goldbachResults.size() > 0) {
                        httpResponse.body() << ": ";
                        for (const auto& sum : goldbachResults) {
                            bool first = true;
                            for (int64_t part : sum) {
                                if (!first) httpResponse.body() << " + ";
                                httpResponse.body() << part;  // Print each part of the sum
                                first = false;
                            }
                            // Separate sums with commas unless it's the last one
                            if (&sum != &goldbachResults.back()) httpResponse.body() << ", ";
                        }
                    }
                    httpResponse.body() << "</p>\n";
                }

            } catch (const std::exception& e) {
                // Handle any parsing error
                httpResponse.body() << "<p>Error: Invalid input detected for '" << number << "'</p>\n";
                return httpResponse.send();
            }
        }

        // Link to try another set of numbers
        httpResponse.body() << "<a href=\"/gold\">Try another set of numbers</a>\n"
                            << "</body>\n"
                            << "</html>\n";
        return httpResponse.send();
    } else {
        // Handle invalid requests
        return serveGoldInvalidRequest(httpResponse);
    }
}

bool GoldWebApp::serveGoldInvalidRequest(HttpResponse& httpResponse) {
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