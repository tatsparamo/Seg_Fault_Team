  #include "FactAnaUri.hpp"
  
  int FactAnaUri::run() {

  }
 void FactAnaUri::consume(reqRes_t client) {
  // If the home page was requested
  // fact/fact si da error
  if (client.httpRequest.getMethod() == "GET" 
    && client.httpRequest.getURI() == "/fact") {
    this->serveHomepage(client.httpRequest, client.httpResponse);
  }

  // If the request starts with "fact/" it's for this web app
  // if (client.httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
  //   return this->serveFactorization(httpRequest, httpResponse);
  // }
}


  bool FactAnaUri::serveHomepage(HttpRequest& httpRequest,
                               HttpResponse& httpResponse) {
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
