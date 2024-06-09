// #include "GoldAnaUri.hpp
// #include <iostream>
// #include <vector>
// #include <string>

// int GoldAnaUri::run() {
//   this->consumeForever();
//   return 0;
// }

// void GoldAnaUri::consume(reqRes_t data) {
//   // If the home page was requested
//   if (data.httpRequest.getMethod() == "GET" 
//     && data.httpRequest.getURI() == "/gold") {
//     this->serveHomepage(data.httpRequest, data.httpResponse);
//   }

//   // If the request starts with "gold/" it's for this web app
//   if (data.httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
//     this->serveAnalysis(data.httpRequest, data.httpResponse);
//   }
// }

// bool GoldAnaUri::serveHomepage(HttpRequest& httpRequest,
//                                HttpResponse& httpResponse) {
//   (void)httpRequest;  // Evitar advertencia de parámetro no utilizado

//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");

//   std::string title = "Gold Analysis";
//   httpResponse.body() << "<!DOCTYPE html>\n"
//                       << "<html lang=\"en\">\n"
//                       << "  <meta charset=\"ascii\"/>\n"
//                       << "  <title>" << title << "</title>\n"
//                       << "  <style>\n"
//                       << "    body { \n"
//                       << "      font-family: monospace;\n"
//                       << "      background-color: #121212;\n"
//                       << "      color: #FFFFFF;\n"
//                       << "    }\n"
//                       << "    label, input, button { \n"
//                       << "      font-family: monospace;\n"
//                       << "    }\n"
//                       << "    button { \n"
//                       << "      background-color: #333333;\n"
//                       << "      color: #FFFFFF;\n"
//                       << "      border: none;\n"
//                       << "      padding: 10px 20px;\n"
//                       << "      margin: 5px;\n"
//                       << "      cursor: pointer;\n"
//                       << "    }\n"
//                       << "    button:hover { \n"
//                       << "      background-color: #444444;\n"
//                       << "    }\n"
//                       << "  </style>\n"
//                       << "  <h1>" << title << "</h1>\n"
//                       << "  <form method=\"get\" action=\"/gold/gold\">\n"
//                       << "   <label for=\"parameters\">Parameters (comma separated):"
//                       << "</label>\n"
//                       << "   <input type=\"text\" name=\"parameters\" required/>\n"
//                       << "   <button type=\"submit\">Analyze</button>\n"
//                       << "  </form>\n"
//                       << "  <a href=\"/\" style=\"text-decoration: none;\">\n"
//                       << "    <button type=\"button\">Back</button>\n"
//                       << "  </a>\n"
//                       << "</html>\n";

//   return httpResponse.send();
// }

// bool GoldAnaUri::serveAnalysis(HttpRequest& httpRequest, HttpResponse& httpResponse) {
//   // Implementación del análisis
// }

// std::string GoldAnaUri::extractKey(const reqRes_t& data) const {
//     std::string uri = data.httpRequest.getURI();
//     std::cout << "Extracting key from URI: " << uri << std::endl;

//     // Definir posibles prefijos para las URIs
//     const std::vector<std::string> prefixes = {"/fact", "/gold"};
//     std::string key = "";

//     for (const auto& prefix : prefixes) {
//         std::size_t startPos = uri.find(prefix);
//         if (startPos != std::string::npos) {
//             // Si se encuentra el prefijo, extraer la clave después del prefijo
//             key = uri.substr(startPos + prefix.length());
//             break;
//         }
//     }

//     // Ajustar el límite de la clave si es necesario
//     if (!key.empty() && key.length() > 4) {
//         key = key.substr(0, 4);
//     }

//     std::cout << "Extracted key: " << key << std::endl;
//     return key;
// }
