#include <iostream>
#include <algorithm>
#include <cassert>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric>
#include <utility>

#include "FactAnaUri.hpp"
#include "PrimeFactSolver.hpp"



int FactAnaUri::run() {
  this->consumeForever();
  return 0;
}

void FactAnaUri::consume(reqRes_t data) {
  // If the home page was requested
  if (data.httpRequest.getMethod() == "GET" 
    && data.httpRequest.getURI() == "/fact") {
    this->serveHomepage(data.httpRequest, data.httpResponse);
  }

  // If the request starts with "fact/" it's for this web app
  if (data.httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    this->serveFactorization(data.httpRequest, data.httpResponse);
  }
}

bool FactAnaUri::serveHomepage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
    // TODO borrar 36
    std::cout << "FAC_ANA_URI" << httpRequest.getURI() << std::endl;
  (void)httpRequest;  // Evitar advertencia de parámetro no utilizado

  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  std::string title = "Prime factorization";
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>\n"
                      << "    body { \n"
                      << "      font-family: monospace;\n"
                      << "      background-color: #121212;\n"
                      << "      color: #FFFFFF;\n"
                      << "    }\n"
                      << "    label, input, button { \n"
                      << "      font-family: monospace;\n"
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
                      << "  <h1>" << title << "</h1>\n"
                      << "  <form method=\"get\" action=\"/fact/fact\">\n"
                      << "   <label for=\"numbers\">Numbers (comma separated):"
                      << "</label>\n"
                      << "   <input type=\"text\" name=\"numbers\" required/>\n"
                      << "   <button type=\"submit\">Factorize</button>\n"
                      << "  </form>\n"
                      << "  <a href=\"/\" style=\"text-decoration: none;\">\n"
                      << "    <button type=\"button\">Back</button>\n"
                      << "  </a>\n"
                      << "</html>\n";

  return httpResponse.send();
}

std::pair<std::vector<int64_t>, std::vector<std::string>>
  FactAnaUri::processNumbers(const std::vector<std::string>& numbers) {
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

std::string FactAnaUri::generateFactorizationHTML(
    const std::vector<std::pair<int64_t,
      std::vector<std::pair<int64_t, int>>>>& factResults) {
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
        if (factor.second > 1) {
          result += "<sup>" + std::to_string(factor.second) + "</sup>";
        }
        first = false;
      }
    }
    result += "</div><br>";
  }
  return result;
}



bool FactAnaUri::serveFactorization(HttpRequest& httpRequest
 , HttpResponse& httpResponse){
  // TODO borrar
  std::cout << httpRequest.getURI() << std::endl;

  
  auto numbers = extractNumbers(httpRequest, httpResponse);
  auto [validNumbers, errorMessages] = processNumbers(numbers);

  // Perform factorization of all valid numbers
  PrimeFactSolver prime;
  auto factResults = prime.factorize_vector(validNumbers);

  // Set up the headers and title of the response page
  // TODO: despues del mas borrar
  std::string title = "Prime Factorization Results" + httpRequest.getURI();
  
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <head><meta charset=\"ascii\"/><title>" << title
                      << "</title></head>\n"
                      << "  <style>\n"
                      << "    body { \n"
                      << "      font-family: monospace;\n"
                      << "      background-color: #121212;\n"
                      << "      color: #FFFFFF;\n"
                      << "    }\n"
                      << "    .number { \n"
                      << "      color: #FFFFFF;\n"
                      << "    }\n"
                      << "    a { \n"
                      << "      color: #BB86FC;\n"
                      << "      text-decoration: none;\n"
                      << "    }\n"
                      << "    a:hover { \n"
                      << "      text-decoration: underline;\n"
                      << "    }\n"
                      << "  </style>\n"
                      << "  <body>\n"
                      << "  <h1>" << title << "</h1>\n";

  // Generate and append factorization results HTML
  httpResponse.body() << generateFactorizationHTML(factResults);

  // Print error messages
  for (const auto& errorMessage : errorMessages) {
    httpResponse.body() << "<div class=\"number\">" << errorMessage
                        << "</div><br>";
  }

  // Add a link to try another factorization
  httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
                      << "  </body>\n"
                      << "</html>\n";

  return httpResponse.send();
}


bool FactAnaUri::serveInvalidRequest(HttpResponse& httpResponse) {
  std::string title = "Invalid request";
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>\n"
                      << "    body { \n"
                      << "      font-family: monospace;\n"
                      << "      background-color: #121212;\n"
                      << "      color: #FFFFFF;\n"
                      << "    }\n"
                      << "    .err { \n"
                      << "      color: red;\n"
                      << "    }\n"
                      << "  </style>\n"
                      << "  <h1 class=\"err\">" << title << "</h1>\n"
                      << "  <p>Invalid request</p>\n"
                      << "  <hr><p><a href=\"/\">Back</a></p>\n"
                      << "</html>\n";
  return httpResponse.send();
}


std::vector<std::string> FactAnaUri::extractNumbers(HttpRequest& httpRequest,
                                                HttpResponse& httpResponse) {
  std::smatch matches;
  std::vector<std::string> decodedNumbers;
  std::regex inQuery("^/fact/fact(/|\\?numbers=)(.*)$");  // Regex to extract
                                                          // numbers after
                                                          // "numbers="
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


std::string FactAnaUri::decodeURL(const std::string& url) {
  std::string result;
  char ch;
  std::string::size_type i;
  unsigned int ii;
  for (i = 0; i < url.length(); i++) {
    if (static_cast<int>(url[i]) == 37) {  // Using static_cast<int> casting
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