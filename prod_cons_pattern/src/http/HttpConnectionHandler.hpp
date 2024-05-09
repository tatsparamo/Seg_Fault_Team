// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include "common.hpp"
#include "Socket.hpp"
#include "Queue.hpp"
#include "Consumer.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "HttpServer.hpp"
#include "NetworkAddress.hpp"

/**
@brief Base class for all web applications that can be registered with the
web server.
*/
class HttpConnectionHandler : public Consumer<Socket>{
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying
  DISABLE_COPY(HttpConnectionHandler);

 public:
  // TODO: pasar puntero a el vector de aplicaciones para que el metodo 
  // TODO: Route pueda utilizar el vector
  /// Constructor
  HttpConnectionHandler() = default;
  /// Destructor
  ~HttpConnectionHandler() = default;
  // consume los sockets

  int run() override;

  void consume(Socket data) override; 

  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse);

};

#endif  // HTTPAPP_H
