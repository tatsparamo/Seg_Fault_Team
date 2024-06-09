// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#ifndef FACTANAURI_H
#define FACTANAURI_H

// #include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"

/**
 * @brief Base class for all web applications that can be registered with the
 * web server.
 */
class FactAnaUri: public Assembler<reqRes_t, reqRes_t> {

 public:
  int run() override;
  void consume(reqRes_t data) override;
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

};
#endif  // FACTANAURI_H