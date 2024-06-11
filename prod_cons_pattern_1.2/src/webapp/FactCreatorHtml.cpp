#include "FactCreatorHtml.hpp"
#include <sstream>
#include <iostream>

int FactCreatorHtml::run() {
  consumeForever();
  return EXIT_SUCCESS;
}

void FactCreatorHtml::consume(std::vector<DataforQueue_fact> factVector) {
  std::cout << "FACT_CREADOR_HTML: Consuming data" << std::endl;
  if (!factVector.empty()) {
    HttpResponse httpResponse = factVector[0].httpResponse;
    generateHTMLResponse(factVector, httpResponse);
  }
}

bool FactCreatorHtml::generateHTMLResponse(std::vector<DataforQueue_fact> factVector,
  HttpResponse & httpResponse) {
  std::ostringstream body;
  std::cout << "FACT_CREATOR"<< std::endl;
  std::string title = "Prime Factorization Results";

  factVector[0].httpResponse.body() << "<!DOCTYPE html>\n"
       << "<html lang=\"en\">\n"
       << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
       << "  <style>\n"
       << "    body { font-family: monospace; background-color: #121212; color: #FFFFFF; }\n"
       << "    .number { color: #FFFFFF; }\n"
       << "    a { color: #BB86FC; text-decoration: none; }\n"
       << "    a:hover { text-decoration: underline; }\n"
       << "  </style>\n"
       << "  <body>\n"
       << "  <h1>" << title << "</h1>\n";

  for (const auto& factData : factVector) {
    factVector[0].httpResponse.body() << "<div class=\"number\">" << factData.number << " = ";
    if (factData.sumsArray.empty()) {
      body << "NA";
    } else {
      bool first = true;
      for (const auto& factor : factData.sumsArray) {
        if (!first) body << " ";
        body << factor.first;
        if (factor.second > 1) {
          body << "<sup>" << factor.second << "</sup>";
        }
        first = false;
      }
    }
    factVector[0].httpResponse.body() << "</div><br>";
  }

  factVector[0].httpResponse.body() << "<a href=\"/fact\">Try another set of numbers</a>\n"
       << "</body>\n"
       << "</html>\n";

  
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  httpResponse.body() << body.str();

  return httpResponse.send();
}
