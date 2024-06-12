 #include "HttpDispatcher.hpp"
 #include <iostream>

 int HttpDispatcher::run(){
  assert(this->consumingQueue);
  while (true) {
    // Get the next data to consume, or block while queue is empty
    const reqRes &data = this->consumingQueue->dequeue();
    // If data is the stop condition, stop the loop
    if (data.active == 0) {
      break;
    }
    // Process this data
    consume(data);
  }
  return 0;
 }

std::string HttpDispatcher::extractKey(const reqRes_t& data)const{
  std:: string uri = data.httpRequest.getURI();
  //  un split de /fact/fact/
  std::string key = uri.substr(1, 4);
  
  
  return key;

}


bool HttpDispatcher::serveNotFound(HttpRequest& httpRequest
  , HttpResponse& httpResponse) const{
  (void)httpRequest;
  // Set HTTP response metadata (headers)
  httpResponse.setStatusCode(404);
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  // Build the body of the response
  std::string title = "Not found";
  httpResponse.body() << "<!DOCTYPE html>\n"
    << "<html lang=\"en\">\n"
    << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace} h1 {color: red}</style>\n"
    << "  <h1>" << title << "</h1>\n"
    << "  <p>The requested resoruce was not found on this server.</p>\n"
    << "  <hr><p><a href=\"/\">Homepage</a></p>\n"
    << "</html>\n";
  // Send the response to the client (user agent)
  return httpResponse.send();
}

// std::string HttpDispatcher::extractKey(const reqRes_t& data) const {
//   std::string uri = data.httpRequest.getURI();
//   std::cout << "Extracting key from URI: " << uri << std::endl;

//   // Definir posibles prefijos para las URIs
//   const std::vector<std::string> prefixes = {"/fact", "/gold"};
//   std::string key = "";

//   for (const auto& prefix : prefixes) {
//       std::size_t startPos = uri.find(prefix);
//       if (startPos != std::string::npos) {
//           // Si se encuentra el prefijo, extraer la clave después del prefijo
//           key = uri.substr(startPos + prefix.length());
//           break;
//       }
//   }

//   // Ajustar el límite de la clave si es necesario
//   if (!key.empty() && key.length() > 4) {
//       key = key.substr(0, 4);
//   }

//   // std::cout << "Extracted key: " << key << std::endl;
//   return key;

// }