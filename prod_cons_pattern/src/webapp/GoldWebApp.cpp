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

std::string GoldWebApp::goldExtractNumbers(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  std::smatch matches;
  std::string decodedNumbers = "";
  std::regex inQuery("^/gold/gold\\?numbers=(.*)$"); // Regex to extract numbers after "numbers="
  if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
    // Decode the URL-encoded numbers string
    std::string encodedNumbers = matches[1];
    decodedNumbers = goldDecodeURL(encodedNumbers);
  } else {
    // Handle invalid requests
    serveGoldInvalidRequest(httpResponse);
  }
  return decodedNumbers;
}

std::vector<std::vector<int64_t>> GoldWebApp::calculateGoldbach(std::vector<int64_t> numbers) {
    std::vector<std::vector<int64_t>> goldbachResults;
    goldbachResults = this->goldbachObj.calculateSums(numbers);
    return goldbachResults;
}

// void GoldWebApp::printGoldbach(std::vector<std::vector<int64_t>> goldbachResults
//     , std::vector<int64_t> numbers, HttpResponse& httpResponse) {
//     int64_t number;
//     int64_t first = 1;

//     // Set up HTTP response header
//     std::string title = "Goldbach Conjecture Results";
//     httpResponse.setHeader("Server", "AttoServer v1.0");
//     httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//     httpResponse.body() << "<!DOCTYPE html>\n"
//                         << "<html lang=\"en\">\n"
//                         << "<head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
//                         << "<body>\n"
//                         << "<h1>" << title << "</h1>\n";

//     for (size_t i = 0; i < goldbachResults.size(); i++) {
//         number = numbers[i];
//         // Handle numbers ≤ 5 with output "NA"
//         if (std::abs(number) <= 5) {
//             httpResponse.body() << "<p>" << number << ": NA</p>\n";
//         } else {
//             // For negative numbers or if there are results, display them
//             if (number < 0 && goldbachResults[i].size() > 0) {
//                 // even numbers
//                 if(number % 2 == 0) {
//                     // Display the number of sums found
//                     httpResponse.body() << "<p>" << number << ": " << goldbachResults[i].size()/2 << " sums";
//                     httpResponse.body() << ": ";
//                     for (size_t j = 0; j < goldbachResults[i].size(); j++) {
//                         if(first) {
//                             httpResponse.body() << goldbachResults[i][j];  // Print each part of the sum
//                             first = false;
//                         } else {
//                             if (j % 2 != 0) {
//                                 httpResponse.body() << " + ";
//                                 httpResponse.body() << goldbachResults[i][j];
//                             } else {
//                                 // Separate sums with commas unless it's the last one
//                                 if (j != goldbachResults[i].size()-1) {
//                                     httpResponse.body() << ", ";
//                                     httpResponse.body() << goldbachResults[i][j];
//                                 } else {
//                                     httpResponse.body() << goldbachResults[i][j];
//                                 }
//                             }
//                         }
                        
//                     }
//                 } else {
//                     // Display the number of sums found
//                     httpResponse.body() << "<p>" << number << ": " << goldbachResults[i].size()/3 << " sums";
//                     httpResponse.body() << ": ";
//                     // odd numbers
//                     for (size_t j = 0; j < goldbachResults[i].size(); j++) {
//                         if(first) {
//                             httpResponse.body() << goldbachResults[i][j];  // Print each part of the sum
//                             first = false;
//                         } else {
//                             if (j % 3 != 0) {
//                                 httpResponse.body() << " + ";
//                                 httpResponse.body() << goldbachResults[i][j];
//                             } else {
//                                 // Separate sums with commas unless it's the last one
//                                 if (j != goldbachResults[i].size()-1) {
//                                     httpResponse.body() << ", ";
//                                     httpResponse.body() << goldbachResults[i][j];
//                                 } else {
//                                     httpResponse.body() << goldbachResults[i][j];
//                                 }
//                             }
//                         }
                        
//                     }
//                 }
                
//             } else {
//                 if (number % 2 == 0) {
//                     httpResponse.body() << "<p>" << number << ": " << goldbachResults[i].size()/2 << " sums";
//                 } else {
//                     httpResponse.body() << "<p>" << number << ": " << goldbachResults[i].size()/3 << " sums";
//                 }
//             }
//             first = true;
//             httpResponse.body() << "</p>\n";
//         }
//     }

//     // link back to goldbach main page
//     httpResponse.body() << "<a href=\"/gold\">Try another set of numbers</a>\n"
//                         << "</body>\n"
//                         << "</html>\n";
// }

void GoldWebApp::printGoldbach(std::vector<std::vector<int64_t>> goldbachResults, std::vector<int64_t> numbers, HttpResponse& httpResponse) {
    int64_t number;

    // Set up HTTP response header
    std::string title = "Goldbach Conjecture Results";
    httpResponse.setHeader("Server", "AttoServer v1.0");
    httpResponse.setHeader("Content-type", "text/html; charset=ascii");
    httpResponse.body() << "<!DOCTYPE html>\n"
                        << "<html lang=\"en\">\n"
                        << "<head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                        << "<body>\n"
                        << "<h1>" << title << "</h1>\n";

    for (size_t i = 0; i < goldbachResults.size(); ++i) {
        number = numbers[i];
        // Handle numbers ≤ 5 with output "NA"
        if (std::abs(number) <= 5) {
            httpResponse.body() << "<p>" << number << ": NA</p>\n";
        } else {
            size_t count = number % 2 == 0 ? goldbachResults[i].size() / 2 : goldbachResults[i].size() / 3;
            httpResponse.body() << "<p>" << number << ": " << count << " sums";

            if (number < 0 && !goldbachResults[i].empty()) {
                // Only print sums for negative numbers
                httpResponse.body() << ": ";
                for (size_t j = 0; j < goldbachResults[i].size(); ++j) {
                    httpResponse.body() << goldbachResults[i][j];
                    if ((number % 2 == 0 && j % 2 == 1) || (number % 2 != 0 && j % 3 == 2)) {
                        if (j + 1 < goldbachResults[i].size()) {
                            httpResponse.body() << ", ";
                        }
                    } else {
                        httpResponse.body() << " + ";
                    }
                }
            }
            httpResponse.body() << "</p>\n";
        }
    }

    // link back to goldbach main page
    httpResponse.body() << "<a href=\"/gold\">Try another set of numbers</a>\n"
                        << "</body>\n"
                        << "</html>\n";
}

bool GoldWebApp::serveGoldbach(HttpRequest& httpRequest, 
    HttpResponse& httpResponse) {

    std::vector<int64_t> numbers;
    std::vector<int64_t> numbersAbs;
    std::string numStr;
    std::string decodedNumbers = goldExtractNumbers(httpRequest, httpResponse);
    std::istringstream iss(decodedNumbers);
    
    // Process each number provided in the query
    while (std::getline(iss, numStr, ',')) {
        int64_t numInt = std::stoll(numStr);  // Convert string to int64_t
        numbers.push_back(numInt);
        numbersAbs.push_back(std::abs(numInt));
    }

    std::vector<std::vector<int64_t>> goldbachResults = calculateGoldbach(numbersAbs);
    printGoldbach(goldbachResults, numbers, httpResponse);
    // catch (const std::exception& e) {
    // // Handle any parsing error
    // httpResponse.body() << "<p>Error: Invalid input detected for '" << number << "'</p>\n";
    // return httpResponse.send();
    // 

    // Link to try another set of numbers
    
    return httpResponse.send();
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