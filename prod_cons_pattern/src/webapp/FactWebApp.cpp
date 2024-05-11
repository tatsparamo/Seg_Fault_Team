// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

#include "primeFact.hpp"
#include "goldbach.hpp"
#include "FactWebApp.hpp"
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

// bool FactWebApp::serveHomepage(HttpRequest& httpRequest
//   , HttpResponse& httpResponse) {
//   (void)httpRequest;

//   // Set HTTP response metadata (headers)
//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");

//   // Build the body of the response
//   std::string title = "Prime factorization";
//   httpResponse.body() << "<!DOCTYPE html>\n"
//     << "<html lang=\"en\">\n"
//     << "  <meta charset=\"ascii\"/>\n"
//     << "  <title>" << title << "</title>\n"
//     << "  <style>body {font-family: monospace}</style>\n"
//     << "  <h1>" << title << "</h1>\n"
//     << "  <form method=\"get\" action=\"/fact/fact\">\n"
//     << "    <label for=\"number\">Number</label>\n"
//     << "    <input type=\"number\" name=\"number\" required/>\n"
//     << "    <button type=\"submit\">Factorize</button>\n"
//     << "  </form>\n"
//     << "</html>\n";

//   // Send the response to the client (user agent)
//   return httpResponse.send();
// }

// bool FactWebApp::serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse) {
//   std::smatch matches;
//   std::regex inQuery("^/fact/fact(/|\\?number=)(-?\\d+)$");  // Permitir números negativos en la regex
//   if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
//     assert(matches.size() >= 3);
//     const int64_t number = std::stoll(matches[2]);

//     if (number < 0) {
//       // Si el número es negativo, envía un mensaje de error.
//       std::string title = "Invalid Number";
//       httpResponse.setHeader("Server", "AttoServer v1.0");
//       httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//       httpResponse.body() << "<!DOCTYPE html>\n"
//                           << "<html lang=\"en\">\n"
//                           << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
//                           << "  <body>\n"
//                           << "  <h1>" << title << "</h1>\n"
//                           << "  <p>" << number << ": invalid number</p>\n"
//                           << "  <a href=\"/fact\">Try another number</a>\n"
//                           << "  </body>\n"
//                           << "</html>\n";
//     } else {
//       // Proceso normal de factorización
//       auto factors = factorize(number);
//       std::string title = "Prime Factorization of " + std::to_string(number);
//       httpResponse.setHeader("Server", "AttoServer v1.0");
//       httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//       httpResponse.body() << "<!DOCTYPE html>\n"
//                           << "<html lang=\"en\">\n"
//                           << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
//                           << "  <body>\n"
//                           << "  <h1>" << title << "</h1>\n"
//                           << "  <div class=\"number\">" << number << "</div>\n"
//                           << "  <div class=\"factors\">";
//       if (factors.empty()) {
//         httpResponse.body() << number << " is either 1 or a prime number.";
//       } else {
//         bool first = true;
//         for (const auto& factor : factors) {
//           if (!first) httpResponse.body() << " ";
//           httpResponse.body() << factor.first;
//           if (factor.second > 1) httpResponse.body() << "<sup>" << factor.second << "</sup>";
//           first = false;
//         }
//       }
//       httpResponse.body() << "</div>\n"
//                           << "  <a href=\"/fact\">Try another number</a>\n"
//                           << "  </body>\n"
//                           << "</html>\n";
//     }
//   } else {
//       return serveInvalidRequest(httpResponse);
//   }

//   return httpResponse.send();
// }

// Método que sirve la página de inicio con el formulario modificado
bool FactWebApp::serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse) {
    (void)httpRequest;  // No usamos el objeto httpRequest directamente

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


// Función de utilidad para decodificar URL
std::string decodeURL(const std::string &url) {
    std::string result;
    char ch;
    int i, ii;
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

// Método que maneja la factorización de múltiples números
bool FactWebApp::serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse) {
    std::smatch matches;
    std::regex inQuery("^/fact/fact(/|\\?numbers=)(.*)$");
    if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
        std::string encodedNumbers = matches[2];
        std::string decodedNumbers = decodeURL(encodedNumbers);
        std::cout << "Decoded numbers string: " << decodedNumbers << std::endl;

        std::vector<int64_t> numbers;
        std::istringstream iss(decodedNumbers);
        std::string number;
        while (std::getline(iss, number, ',')) {
            try {
                numbers.push_back(std::stoll(number));
                std::cout << "Processed number: " << number << std::endl;
            } catch (std::exception& e) {
                std::cout << "Invalid input: " << number << std::endl;
                httpResponse.body() << "<div class=\"number\">" << number << ": Invalid input</div><br>";
                continue;
            }
        }

        auto factorsMap = factorize_vector(numbers);

        std::string title = "Prime Factorization Results";
        httpResponse.setHeader("Server", "AttoServer v1.0");
        httpResponse.setHeader("Content-type", "text/html; charset=ascii");
        httpResponse.body() << "<!DOCTYPE html>\n"
                            << "<html lang=\"en\">\n"
                            << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                            << "  <body>\n"
                            << "  <h1>" << title << "</h1>\n";
        for (const auto& pair : factorsMap) {
            httpResponse.body() << "<div class=\"number\">" << pair.first << " = ";
            if (pair.second.empty() || pair.first <= 1) {
                httpResponse.body() << "is either 1 or a prime number";
            } else {
                bool first = true;
                for (const auto& factor : pair.second) {
                    if (!first) httpResponse.body() << " * ";
                    httpResponse.body() << factor.first;
                    if (factor.second > 1) httpResponse.body() << "<sup>" << factor.second << "</sup>";
                    first = false;
                }
            }
            httpResponse.body() << "</div><br>";
        }
        httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
                            << "  </body>\n"
                            << "</html>\n";

        return httpResponse.send();
    } else {
        std::cout << "Invalid request pattern." << std::endl;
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

