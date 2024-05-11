// // Copyright 2024 Tatiana Paramo & Giuliana Ortega. Universidad de Costa Rica.

// #include <algorithm>
// #include <cassert>
// #include <iostream>
// #include <regex>
// #include <stdexcept>
// #include <string>
// #include "GoldWebApp.hpp"



// GoldWebApp::GoldWebApp() {}

// GoldWebApp::~GoldWebApp() {}

// void GoldWebApp::start() {
//   // TODO(you): Start producers, consumers, assemblers...
// }

// void GoldWebApp::stop() {
//   // TODO(you): Stop producers, consumers, assemblers...
// }

// bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
//     HttpResponse& httpResponse) {
//   // If the home page was asked
//   if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/gold") {
//     return this->serveHomepage(httpRequest, httpResponse);
//   }

//   // If the request starts with "Gold/" is for this web app
//   if (httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
//     return this->serveGoldbach(httpRequest, httpResponse);
//   }

//   // Unrecognized request
//   return false;
// }

// /**
//  * 
// go
// // TODO(you): Fix code redundancy in the following methods

// bool GoldWebApp::serveHomepage(HttpRequest& httpRequest
//   , HttpResponse& httpResponse) {
//   (void)httpRequest;

//   // Set HTTP response metadata (headers)
//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");

//   // Build the body of the response
//   // TODO: input type = text
//   std::string title = "Goldbach Sums";
//   httpResponse.body() << "<!DOCTYPE html>\n"
//     << "<html lang=\"en\">\n"
//     << "  <meta charset=\"ascii\"/>\n"
//     << "  <title>" << title << "</title>\n"
//     << "  <style>body {font-family: monospace}</style>\n"
//     << "  <h1>" << title << "</h1>\n"
//     << "  <form method=\"get\" action=\"/gold/gold\">\n"
//     << "    <label for=\"number\">Number</label>\n" 
//     << "    <input type=\"text\" name=\"number\" required/>\n"
//     << "    <button type=\"submit\">Goldbach Sums</button>\n"
//     << "  </form>\n"
//     << "</html>\n";

//   // Send the response to the client (user agent)
//   return httpResponse.send();
// }
// */



// bool GoldWebApp::serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse) {
//     std::smatch matches;
//     std::regex inQuery("^/gold/gold\\?number=(-?\\d+)$");
//     std::vector<int> numbers;
//     std::string resultString = "";

//     if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
//       int sizeMatches = matches.size();
//       for (int i = 0; i < sizeMatches; i++) {
//         numbers.push_back(std::stoi(matches[i]));
//       }
//       std::vector<std::vector<int>> goldbachResults = this->goldbach.calculateSums(numbers);
//       std::string title = "Goldbach's Conjecture";
//       httpResponse.setHeader("Server", "AttoServer v1.0");
//       httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//       if(numbers[0] % 2 == 0) {
//         // par
//         if(numbers[0] < 0) {
//           // negativo
//           for (int i = 0; i < goldbachResults[0].size(); i++) {
//             if (i == 0 || (i % 2 != 0 && i != goldbachResults[0].size()-1)) {
//               resultString += (std::to_string(goldbachResults[0][i]) + " + ");
//             } else {
//               if (i != goldbachResults[0].size()-1) {
//                 resultString += (std::to_string(goldbachResults[0][i]) + " , ");
//               } else {
//                 resultString += std::to_string(goldbachResults[0][i]);
//               }
//             }
//           }
//           // impar
//         } else {
//           // positivo
//           resultString = std::to_string(goldbachResults[0].size()/2) + " sums";
//         }
//       } else {
//         //impar
//         if(numbers[0] < 0) {
//           //negativo
//           for (int i = 0; i < goldbachResults[0].size(); i++) {
//             if (i == 0 || (i % 3 != 0 && i != goldbachResults[0].size()-1)) {
//               resultString += (std::to_string(goldbachResults[0][i]) + " + ");
//             } else {
//               if (i != goldbachResults[0].size()-1) {
//                 resultString += (std::to_string(goldbachResults[0][i]) + " , ");
//               } else {
//                 resultString += std::to_string(goldbachResults[0][i]);
//               }
//             }
//           }
//         } else {
//           // positivo
//           resultString = std::to_string(goldbachResults[0].size()/2) + " sums";
//         }
//       }
//       httpResponse.body() << "<!DOCTYPE html>\n"
//                           << "<html lang=\"en\">\n"
//                           << "<head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
//                           << "<body>\n"
//                           << "<h1>" << title << "</h1>\n"
//                           << "<p>Results for " << numbers[0] << ": " << resultString << "</p>\n"  // Cambiado para eliminar la repetición del número
//                           << "<a href=\"/gold\">Try another number</a>\n"
//                           << "</body>\n"
//                           << "</html>\n";
//       return httpResponse.send();
//     } else {
//       return serveGoldInvalidRequest(httpResponse);
//     }
//   }

// bool GoldWebApp::serveGoldInvalidRequest(HttpResponse& httpResponse) {
//   std::string title = "Invalid request";
//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//   httpResponse.body() << "<!DOCTYPE html>\n"
//                       << "<html lang=\"en\">\n"
//                       << "  <meta charset=\"ascii\"/>\n"
//                       << "  <title>" << title << "</title>\n"
//                       << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
//                       << "  <h1 class=\"err\">" << title << "</h1>\n"
//                       << "  <p>Invalid request </p>\n"
//                       << "  <hr><p><a href=\"/\">Back</a></p>\n"
//                       << "</html>\n";
//   return httpResponse.send();
// }