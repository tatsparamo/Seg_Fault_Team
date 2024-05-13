// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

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

bool FactWebApp::serveFactorization(HttpRequest& httpRequest, HttpResponse& httpResponse) {
    // Intenta encontrar la correspondencia con la expresión regular para extraer números
    PrimeFactSolver prime; 
    std::smatch matches;
    std::regex inQuery("^/fact/fact(/|\\?numbers=)(.*)$");
    if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
        // Extrae los números codificados de la URL
        std::string encodedNumbers = matches[2];
        // Decodifica los números
        std::string decodedNumbers = decodeURL(encodedNumbers);
        std::vector<int64_t> numbers;
        std::istringstream iss(decodedNumbers);
        std::string number;

        // Procesa cada número extraído de la URL
        while (std::getline(iss, number, ',')) {
            try {
                // Intenta convertir la cadena a un número de 64 bits y añadirlo al vector
                numbers.push_back(std::stoll(number));
            } catch (std::exception& e) {
                // Maneja la excepción para entradas inválidas y continúa con el próximo número
                httpResponse.body() << "<div class=\"number\">" << number << ": Invalid input</div><br>";
                continue;
            }
        }

        // Realiza la factorización de todos los números y obtiene los resultados
        std::vector<std::pair<int64_t, std::vector<std::pair<int64_t, int>>>> results = prime.factorize_vector(numbers);

        // Configura los encabezados y el título de la página de respuesta
        std::string title = "Prime Factorization Results";
        httpResponse.setHeader("Server", "AttoServer v1.0");
        httpResponse.setHeader("Content-type", "text/html; charset=ascii");
        httpResponse.body() << "<!DOCTYPE html>\n"
                            << "<html lang=\"en\">\n"
                            << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
                            << "  <body>\n"
                            << "  <h1>" << title << "</h1>\n";

        // Itera sobre cada resultado y forma el HTML para mostrarlo
        for (const auto& result : results) {
            httpResponse.body() << "<div class=\"number\">" << result.first << " = ";
            // Verifica si el número es 1 o no tiene factores (es primo)
            if (result.second.empty() || result.first <= 1) {
                httpResponse.body() << "NA";
            } else {
                // Formatea los factores primos y sus potencias, separados por espacios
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

        // Agrega un enlace para probar otra factorización
        httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
                            << "  </body>\n"
                            << "</html>\n";

        return httpResponse.send();
    } else {
        // Maneja solicitudes inválidas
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

