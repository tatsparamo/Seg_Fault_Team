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
#include "HttpApp.hpp"

/**
@brief Base class for all web applications that can be registered with the
web server.
*/
class HttpConnectionHandler : public virtual Consumer<Socket>{
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying
  DISABLE_COPY(HttpConnectionHandler);

 public:
  // TODO: pasar puntero a el vector de aplicaciones para que el metodo 
  // TODO: Route pueda utilizar el vector
  /// Constructor
  HttpConnectionHandler(std::vector<HttpApp*>* applications, 
    Queue<Socket>* queueSockets);
  /// Destructor
  ~HttpConnectionHandler() = default;
  // consume los sockets

protected:
  // puntero a applications para que route las use
  // para manejar un puntero al vector y no solamente un vector
  std::vector<HttpApp*>* applications;
  Queue<Socket>* queueSockets;
  int run();
  void consume(Socket data); 
  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse);
  /// Called each time an HTTP request is received. Web server should analyze
  /// the request object and assemble a response with the response object.
  /// Finally send the response calling the httpResponse.send() method.
  /// @return true on success and the server will continue handling further
  /// HTTP requests, or false if server should stop accepting requests from
  /// this client (e.g: HTTP/1.0)
  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /// Route, that provide an answer according to the URI value
  /// For example, home page is handled different than a number
  bool route(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /// Sends a page for a non found resouce in this server. This method is called
  /// if none of the registered web applications handled the request.
  /// If you want to override this method, create a web app, e.g NotFoundWebApp
  /// that reacts to all URIs, and chain it as the last web app
  bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // HTTPAPP_H
