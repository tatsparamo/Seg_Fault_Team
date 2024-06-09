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
    this->analizeUris(data.httpRequest, data.httpResponse);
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




void FactAnaUri::analizeUris(HttpRequest& httpRequest
 , HttpResponse& httpResponse){
  // TODO borrar
  std::cout << "FACT_ANA_URI" << httpRequest.getURI() << std::endl;
  std::cout << "FACT_ANA_URI - analizando uris" << std::endl;
  Data_t od = Data_t (httpRequest, httpResponse);
  this->produce(od);
}

