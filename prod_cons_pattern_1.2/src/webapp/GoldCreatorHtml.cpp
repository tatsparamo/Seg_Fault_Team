// #include "GoldCreatorHtml.hpp"
// #include <sstream>
// #include <iostream>

// int GoldCreatorHtml::run() {
//   consumeForever();
//   return EXIT_SUCCESS;
// }

// void GoldCreatorHtml::consume(std::vector<DataforQueue_gold> goldVector) {
//   std::cout << "GOLD_CREADOR_HTML: Consumiendo datos" << std::endl;
//   if (!goldVector.empty()) {
//     HttpResponse httpResponse = goldVector[0].httpResponse;
//     generateHTMLResponse(goldVector, httpResponse);
//   } else {
//     std::cerr << "GOLD_CREADOR_HTML: Vector de datos vacío recibido" << std::endl;
//   }
// }

// bool GoldCreatorHtml::generateHTMLResponse(std::vector<DataforQueue_gold> goldVector, HttpResponse& httpResponse) {
//   std::ostringstream body;
//   std::cout << "GOLD_CREATOR: Generando respuesta HTML" << std::endl;
//   std::string title = "Goldbach Sums Results";

//   body << "<!DOCTYPE html>\n"
//        << "<html lang=\"en\">\n"
//        << "  <head><meta charset=\"ascii\"/><title>" << title << "</title></head>\n"
//        << "  <style>\n"
//        << "    body { font-family: monospace; background-color: #121212; color: #FFFFFF; }\n"
//        << "    .number { color: #FFFFFF; }\n"
//        << "    a { color: #BB86FC; text-decoration: none; }\n"
//        << "    a:hover { text-decoration: underline; }\n"
//        << "  </style>\n"
//        << "  <body>\n"
//        << "  <h1>" << title << "</h1>\n";

//   for (const auto& goldData : goldVector) {
//     int64_t factor = goldData.number;
//     int64_t interval = 2;
//     int64_t currentIndex = 0;
//     body << "<div class=\"number\">" << factor << " = ";
//     if (goldData.valid) {
//       if (factor > 5 || factor < -5) { // greater than 5
//         if (factor % 2 == 0) { // even
//           interval = 2;
//         } else { // odd
//           interval = 1;
//         }

//         int64_t sumCount = goldData.sumsArray.size() / (interval+1);

//         if (factor < 0) { // negative
//           body << sumCount << " sums: ";
//           for (int64_t sumNum = 0; sumNum < goldData.sumsArray.size(); sumNum++) {
//             if (currentIndex != interval) { // suma no la ultima del grupo
//               body << goldData.sumsArray[sumNum] << " + ";
//               currentIndex++;
//             } else { // si es la ultima
//               if (sumNum != goldData.sumsArray.size()-1) { // no es ultima suma total
//                 body << goldData.sumsArray[sumNum] << ", ";
//                 currentIndex = 0;
//               } else {
//                 body << goldData.sumsArray[sumNum] << "\n";
//               }
//             }
//           }
//         } else { // positive
//           body << sumCount << " sums\n";
//         }
//       } else { // less or equal to 5
//         body << "NA\n";
//       }
//     } else {
//       body << "invalid number";
//     }
//     body << "</div><br>";
//   }

//   body << "<a href=\"/fact\">Try another set of numbers</a>\n"
//        << "</body>\n"
//        << "</html>\n";

//   httpResponse.setHeader("Server", "AttoServer v1.1");
//   httpResponse.setHeader("Content-type", "text/html; charset=ascii");
//   httpResponse.body() << body.str();

//   std::cout << "GOLD_CREATOR: Enviando respuesta" << std::endl;
//   bool result = httpResponse.send();
//   std::cout << "GOLD_CREATOR: Respuesta enviada, resultado: " << result << std::endl;
//   return result;
// }
