// #include <iostream>
// #include <algorithm>
// #include <cassert>
// #include <regex>
// #include <stdexcept>
// #include <string>
// #include <numeric>
// #include <utility>

// #include "GoldSolver.hpp"
// #include "GoldBachSolver.hpp"

// int GoldSolver::run() {
//   consumeForever();
//   return 0;
// }

// void GoldSolver::consume(DataforQueue_gold data) {
//   // If the request starts with "fact/" it's for this web app
//   std::cout << "GOLD_SOLVER"<< data.httpRequest.getURI() << std::endl;

//   if (data.httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
//     this->serveGoldbach(data.httpRequest, data.httpResponse, data);
//     if(data.valid) {
//       this->generateResults(data);
//     }
//   }
// }

// std::pair<std::vector<int64_t>, std::vector<std::string>>
//   GoldSolver::processNumbers(const std::vector<std::string>& numbers) {
//   std::vector<int64_t> validNumbers;
//   std::vector<std::string> errorMessages;
//   for (const auto& number : numbers) {
//     try {
//       int64_t numInt = std::stoll(number);
//       validNumbers.push_back(numInt);
//     } catch (std::exception& e) {
//       errorMessages.push_back(number + ": INVALID INPUT");
//     }
//   }
//   return {validNumbers, errorMessages};
// }


// // std::string GoldSolver::generateFactorizationHTML(
// //     const std::vector<std::pair<int64_t,
// //       std::vector<std::pair<int64_t, int>>>>& factResults) {
// //   std::string result;
// //   for (const auto& res : factResults) {
// //     result += "<div class=\"number\">" + std::to_string(res.first) + " = ";
// //     if (res.second.empty() || res.first <= 1) {
// //       result += "NA";
// //     } else {
// //       bool first = true;
// //       for (const auto& factor : res.second) {
// //         if (!first) result += " ";
// //         result += std::to_string(factor.first);
// //         if (factor.second > 1) {
// //           result += "<sup>" + std::to_string(factor.second) + "</sup>";
// //         }
// //         first = false;
// //       }
// //     }
// //     result += "</div><br>";
// //   }
// //   return result;
// // }

// bool GoldSolver::serveGoldbach(HttpRequest& httpRequest
//  , HttpResponse& httpResponse, DataforQueue_gold data){

//   // auto numbers = extractNumbers(httpRequest, httpResponse);
//   // auto [validNumbers, errorMessages] = processNumbers(numbers);

//   // Perform factorization of all valid numbers
//   // PrimeFactSolver prime;
//   // auto factResults = prime.factorize_vector(validNumbers);

//   // Set up the headers and title of the response page
//   // TODO: despues del mas borrar

//    std::cout << "Gold_SOLVER_analize"<< httpRequest.getURI() << std::endl;
//   std::string title = "Prime Factorization Results" + httpRequest.getURI();
  
//   httpResponse.setHeader("Server", "AttoServer v1.0");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//   httpResponse.body() << "<!DOCTYPE html>\n"
//                       << "<html lang=\"en\">\n"
//                       << "  <head><meta charset=\"ascii\"/><title>" << title
//                       << "</title></head>\n"
//                       << "  <style>\n"
//                       << "    body { \n"
//                       << "      font-family: monospace;\n"
//                       << "      background-color: #121212;\n"
//                       << "      color: #FFFFFF;\n"
//                       << "    }\n"
//                       << "    .number { \n"
//                       << "      color: #FFFFFF;\n"
//                       << "    }\n"
//                       << "    a { \n"
//                       << "      color: #BB86FC;\n"
//                       << "      text-decoration: none;\n"
//                       << "    }\n"
//                       << "    a:hover { \n"
//                       << "      text-decoration: underline;\n"
//                       << "    }\n"
//                       << "  </style>\n"
//                       << "  <body>\n"
//                       << "  <h1>" << title << "</h1>\n";

//   // Generate and append factorization results HTML
//   // httpResponse.body() << generateFactorizationHTML(factResults);

//   // // Print error messages
//   // for (const auto& errorMessage : errorMessages) {
//   //   httpResponse.body() << "<div class=\"number\">" << errorMessage
//   //                       << "</div><br>";
//   // }

//   // // Add a link to try another factorization
//   // httpResponse.body() << "  <a href=\"/fact\">Try another set of numbers</a>\n"
//   //                     << "  </body>\n"
//   //                     << "</html>\n";

//   return httpResponse.send();

//   // verifficar si el numero es valido
  
//   //return true; // temporal
// }


// void GoldSolver::generateResults(DataforQueue_gold& data){
//   GoldBachSolver factor;
//   DataforQueue_gold od;
//   // od==data;
//   data.sumsArray = factor.calculateSums(data.number);
 
//   this->produce(data);
// }