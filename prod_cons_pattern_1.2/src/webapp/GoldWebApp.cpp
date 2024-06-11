// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>

// #include <algorithm>
// #include <cassert>
// #include <iostream>
// #include <regex>
// #include <stdexcept>
// #include <string>
// #include <numeric>
// #include <utility>

// #include "GoldWebApp.hpp"
// #include "HttpRequest.hpp"
// #include "HttpResponse.hpp"

// GoldWebApp::GoldWebApp() {}

// GoldWebApp::~GoldWebApp() {}

// void GoldWebApp::start() {
//   // TODO(you): Start producers, consumers, assemblers...
//   this->key = "gold";

//   // instanciar Analizador URI
//   this->anaUri = new GoldAnaUri();
//   this->anaUri->createOwnQueue();

//   //  Solvers
//   this->solvers.resize(std::thread::hardware_concurrency());
//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i] = new GoldSolver();
//     this->solvers[i]->createOwnQueue();  // cada solver cola propia
//     if (i > 0) {
//       this->solvers[i]->setConsumingQueue(this->solvers[0]->getConsumingQueue());
//     }
//   }

//   // instanciar Ordenador
//   this->ordenador = new GoldOrdenador();
//   this->ordenador->createOwnQueue();

//   // TODO: instanciar CreadorHtml

//   // comunicación Analizador URI -> Solvers
//   this->anaUri->setProducingQueue(this->solvers[0]->getConsumingQueue());

//   // comunicación Solvers -> Ordenador
//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i]->setProducingQueue(this->ordenador->getConsumingQueue());
//   }

//   // TODO: definir comunicación Ordenador

//   // TODO: definir comunicación CreadorHtml

//   // definir cola de entrada
//   this->entranceQueue = this->anaUri->getConsumingQueue();
  
//   // iniciar los hilos 
//   this->anaUri->startThread();
//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i]->startThread();
//   }
// }

// void GoldWebApp::stop() {
//   // TODO(you): Stop producers, consumers, assemblers...
// }

// bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
//                                    HttpResponse& httpResponse) {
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

// // TODO(you): Fix code redundancy in the following methods

// bool GoldWebApp::serveHomepage(HttpRequest& httpRequest,
//                                HttpResponse& httpResponse) {
//   (void)httpRequest;  // Evitar advertencia de parámetro no utilizado

//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");

//   std::string title = "Goldbach Sums";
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
//                       << "    <label for=\"numbers\">Numbers (comma separated):"
//                       << "</label>\n"
//                       << "    <input type=\"text\" name=\"numbers\" required/>\n"
//                       << "    <button type=\"submit\">Calculate Goldbach Sums</button>\n"
//                       << "  </form>\n"
//                       << "  <a href=\"/\" style=\"text-decoration: none;\">\n"
//                       << "    <button type=\"button\">Back</button>\n"
//                       << "  </a>\n"
//                       << "</html>\n";

//   return httpResponse.send();
// }

// std::string goldDecodeURL(const std::string& url) {
//   std::string result;
//   char ch;
//   std::string::size_type i;
//   unsigned int ii;
//   for (i = 0; i < url.length(); i++) {
//     if (static_cast<int>(url[i]) == 37) {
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

// std::string GoldWebApp::extractNumbers(HttpRequest& httpRequest,
//                                            HttpResponse& httpResponse) {
//   std::smatch matches;
//   std::string decodedNumbers = "";
//   std::regex inQuery(
//       "^/gold/gold\\?numbers=(.*)$");  // Regex
//   if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
//     // Decode the URL-encoded numbers string
//     std::string encodedNumbers = matches[1];
//     decodedNumbers = goldDecodeURL(encodedNumbers);
//   } else {
//     // Handle invalid requests
//     serveGoldInvalidRequest(httpResponse);
//   }
//   return decodedNumbers;
// }

// std::vector<std::vector<int64_t>> GoldWebApp::calculateGoldbach(
//     std::vector<int64_t> numbers) {
//   std::vector<std::vector<int64_t>> goldbachResults;
//   goldbachResults = this->goldbachObj.calculateSums(numbers);
//   return goldbachResults;
// }

// void GoldWebApp::printGoldbach(std::vector<std::vector<int64_t>>
//   goldbachResults, std::vector<int64_t> numbers, HttpResponse& httpResponse) {
//   int64_t number;

//   // Set up HTTP response header
//   std::string title = "Goldbach Conjecture Results";
//   httpResponse.setHeader("Server", "AttoServer v1.0");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//   httpResponse.body() << "<!DOCTYPE html>\n"
//                       << "<html lang=\"en\">\n"
//                       << "<head><meta charset=\"ascii\"/><title>" << title
//                       << "</title></head>\n"
//                       << "<style>\n"
//                       << "  body { \n"
//                       << "    font-family: monospace;\n"
//                       << "    background-color: #121212;\n"
//                       << "    color: #FFFFFF;\n"
//                       << "  }\n"
//                       << "  .number { \n"
//                       << "    color: #FFFFFF;\n"
//                       << "  }\n"
//                       << "  a { \n"
//                       << "    color: #BB86FC;\n"
//                       << "    text-decoration: none;\n"
//                       << "  }\n"
//                       << "  a:hover { \n"
//                       << "    text-decoration: underline;\n"
//                       << "  }\n"
//                       << "</style>\n"
//                       << "<body>\n"
//                       << "<h1>" << title << "</h1>\n";

//   for (size_t i = 0; i < goldbachResults.size(); ++i) {
//     number = numbers[i];
//     // Handle numbers ≤ 5 with output "NA"
//     if (std::abs(number) <= 5) {
//       httpResponse.body() << "<p class=\"number\">" << number << ": NA</p>\n";
//     } else {
//       size_t count = number % 2 == 0 ? goldbachResults[i].size() / 2
//                                      : goldbachResults[i].size() / 3;
//       httpResponse.body() << "<p class=\"number\">" << number << ": " << count
//                           << " sums";

//       if (number < 0 && !goldbachResults[i].empty()) {
//         // Only print sums for negative numbers
//         httpResponse.body() << ": ";
//         for (size_t j = 0; j < goldbachResults[i].size(); ++j) {
//           httpResponse.body() << goldbachResults[i][j];
//           if ((number % 2 == 0 && j % 2 == 1) ||
//               (number % 2 != 0 && j % 3 == 2)) {
//             if (j + 1 < goldbachResults[i].size()) {
//               httpResponse.body() << ", ";
//             }
//           } else {
//             httpResponse.body() << " + ";
//           }
//         }
//       }
//       httpResponse.body() << "</p>\n";
//     }
//   }

//   // link back to goldbach main page
//   httpResponse.body() << "<a href=\"/gold\">Try another set of numbers</a>\n"
//                       << "</body>\n"
//                       << "</html>\n";
// }

// bool GoldWebApp::serveGoldbach(HttpRequest& httpRequest,
//                                HttpResponse& httpResponse) {
//   std::vector<int64_t> numbers;
//   std::vector<int64_t> numbersAbs;
//   std::string numStr;
//   std::string decodedNumbers = goldExtractNumbers(httpRequest, httpResponse);
//   std::istringstream iss(decodedNumbers);

//   while (std::getline(iss, numStr, ',')) {
//     int64_t numInt = std::stoll(numStr);
//     numbers.push_back(numInt);
//     numbersAbs.push_back(std::abs(numInt));
//   }

//   std::vector<std::vector<int64_t>> goldbachResults =
//       calculateGoldbach(numbersAbs);
//   printGoldbach(goldbachResults, numbers, httpResponse);

//   return httpResponse.send();
// }

// bool GoldWebApp::serveGoldInvalidRequest(HttpResponse& httpResponse) {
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
