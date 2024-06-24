// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
 #include <iostream>
 #include <string>
 #include "HttpDispatcher.hpp"


int HttpDispatcher::run()  {
  assert(this->consumingQueue);
  while (true) {
    // Get the next data to consume, or block while queue is empty
    const reqRes &data = this->consumingQueue->dequeue();
    // If data is the stop condition, stop the loop
    if (data.active == 0) {
      break;
    }
    consume(data);
  }

  // TODO(you): enviar condiciones de parada a todos los apps

  return 0;
}

std::string HttpDispatcher::extractKey(const reqRes_t& data)const {
  std:: string uri = data.httpRequest.getURI();
  //  un split de /fact/fact/
  std::string key = uri.substr(1, 4);
  return key;
}
bool HttpDispatcher::serveNotFound(HttpRequest& httpRequest
  , HttpResponse& httpResponse) const {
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
