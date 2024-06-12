 #include "HttpDispatcher.hpp"
 #include <iostream>

 int HttpDispatcher::run(){
  this->consumeForever();

  // TODO: condiciones de parada

  return 0;
 }

std::string HttpDispatcher::extractKey(const reqRes_t& data)const{
  std:: string uri = data.httpRequest.getURI();
  // TODO un split de /fact/fact/

  std::string key = uri.substr(1, 4);
  return key;
}

// std::string HttpDispatcher::extractKey(const reqRes_t& data) const {
//   // std::string uri = data.httpRequest.getURI();
//   // std::cout << "Extracting key from URI: " << uri << std::endl;

//   // // Definir posibles prefijos para las URIs
//   // const std::vector<std::string> prefixes = {"/fact", "/gold"};
//   // std::string key = "";

//   // for (const auto& prefix : prefixes) {
//   //     std::size_t startPos = uri.find(prefix);
//   //     if (startPos != std::string::npos) {
//   //         // Si se encuentra el prefijo, extraer la clave después del prefijo
//   //         key = uri.substr(startPos + prefix.length());
//   //         break;
//   //     }
//   // }

//   // // Ajustar el límite de la clave si es necesario
//   // if (!key.empty() && key.length() > 4) {
//   //     key = key.substr(0, 4);
//   // }

//   // std::cout << "Extracted key: " << key << std::endl;
//   // return key;


//  HttpRequest httpRequest = data.httpRequest;
//   HttpResponse httpResponse = data.httpResponse;

//   std::string uri = data.httpRequest.getURI();
//   std::string key = "/";

//   if (uri == "/") {
//     // When uri is /, show the homepage
//    // this->serveHomepage(httpRequest, httpResponse);
//   } else {
//     // Get the they from URI
//     key = uri.substr(1, 4);
//   }

//   if (key != "fact" && key != "gold" && key != "/") {
//     // If the key is invalid shows a error page
//     //serveNotFound(httpRequest, httpResponse);
//   }
// return key;
















// }