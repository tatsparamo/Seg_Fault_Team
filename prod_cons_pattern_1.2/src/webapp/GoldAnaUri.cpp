// #include <iostream>
// #include <algorithm>
// #include <cassert>
// #include <regex>
// #include <stdexcept>
// #include <string>
// #include <numeric>
// #include <utility>

// #include "GoldAnaUri.hpp"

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
//     this->analizeUris(data.httpRequest, data.httpResponse);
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

// void GoldAnaUri::analizeUris(HttpRequest& httpRequest, HttpResponse& httpResponse) {
//   std::cout << "GOLD_ANA_URI" << httpRequest.getURI() << std::endl;
//   std::cout << "GOLD_ANA_URI - analizando uris" << std::endl;
  
//   auto numbers = extractNumbers(httpRequest, httpResponse);
//   // TODO id tiene que ser cambiante?
//   int64_t id = 0;
//   int64_t index = 0;
  
//   for (const auto& number : numbers) {
//     DataforQueue_gold od;
//     od.number = number;
//     if (number < 0 || number > std::numeric_limits<int64_t>::max()) {
//       std::cerr << number << ": invalid number" << std::endl;
//       od.valid = false;
//     } else {
//       od.valid = true;
//     }
    
//     od.index = index;
//     od.id = id;
//     od.httpResponse = httpResponse;
//     od.httpRequest = httpRequest;
//     od.totalNums = numbers.size();
    
//     this->produce(od);
//    // id++;
//     index++;
//   }
// }

// std::vector<int64_t> GoldAnaUri::extractNumbers(HttpRequest& httpRequest
//   , HttpResponse& httpResponse) {
//   std::smatch matches;
//   std::vector<int64_t> decodedNumbers;
//   // Regex to extract numbers after "numbers="
//   std::regex inQuery("^/gold/gold(/|\\?numbers=)(.*)$");
  
//   if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
//     // Decode the URL-encoded numbers string
//     std::string encodedNumbers = matches[2];
//     std::string decodedString = decodeURL(encodedNumbers);
//     std::istringstream iss(decodedString);
//     std::string number;
    
//     while (std::getline(iss, number, ',')) {
//       try {
//         int64_t numInt = std::stoll(number);
//         decodedNumbers.push_back(numInt);
//       } catch (const std::exception& e) {
//         // Handle conversion error if necessary
//         std::cerr << number << ": INVALID INPUT" << std::endl;
//       }
//     }
//   } else {
//     // Handle invalid requests
//     serveInvalidRequest(httpResponse);
//   }
  
//   return decodedNumbers;
// }

// std::string GoldAnaUri::decodeURL(const std::string& url) {
//   std::string result;
//   char ch;
//   std::string::size_type i;
//   unsigned int ii;
//   for (i = 0; i < url.length(); i++) {
//     if (static_cast<int>(url[i]) == 37) {  // Using static_cast<int> casting
//       sscanf(url.substr(i + 1, 2).c_str(), "%x", &ii);
//       ch = static_cast<char>(ii);
//       result += ch;
//       i = i + 2;
//     } else if (url[i] == '+') {
//       result += ' ';
//     } else {
//       result += url[i];
//     }
//   }
//   return result;
  
// }

// bool GoldAnaUri::serveInvalidRequest(HttpResponse& httpResponse) {
//   std::string title = "Invalid request";
//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");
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
//                       << "    .err { \n"
//                       << "      color: red;\n"
//                       << "    }\n"
//                       << "  </style>\n"
//                       << "  <h1 class=\"err\">" << title << "</h1>\n"
//                       << "  <p>Invalid request</p>\n"
//                       << "  <hr><p><a href=\"/\">Back</a></p>\n"
//                       << "</html>\n";
//   return httpResponse.send();
// }

// /**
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
// **/
