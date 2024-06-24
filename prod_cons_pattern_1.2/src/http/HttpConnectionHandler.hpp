// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
/**
 * @file HttpConnectionHandler.hpp
 * @authors Tatiana Paramo, Giuliana Ortega, Andres Murillo, Isabella Rodriguez
 * @brief Declaration of HttpConnectionHandler class.
 */

#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include <vector>
#include <string>
#include "common.hpp"
#include "Socket.hpp"
#include "Queue.hpp"
#include "Consumer.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "HttpServer.hpp"
#include "NetworkAddress.hpp"
#include "HttpApp.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"

/**
 * @brief Base class for all web applications that can be registered with the
 * web server.
 */
class HttpConnectionHandler: public Assembler<Socket, reqRes> {
  DISABLE_COPY(HttpConnectionHandler);

 public:
  /**
   * @brief Default constructor.
   */ 
  HttpConnectionHandler();
  /**
   * @brief Constructor.
   * @param applications Pointer to the vector of applications.
   * @param queueSockets Pointer to the queue of sockets.
   */
  HttpConnectionHandler(std::vector<HttpApp*>* applications = nullptr,
                        Queue<Socket>* queueSockets = nullptr);

  /**
   * @brief Destructor.
   */
  ~HttpConnectionHandler();

 protected:
  // TODO(you): doxygen
  std::vector<HttpApp*>* applications;   // Ptr to the vector of applications.
  // TODO(you): doxygen
  Queue<Socket>* queueSockets;           // Ptr to the queue of sockets.

  /**
   * @brief Runs the HTTP connection handler.
   * @return Exit status.
   */
  int run() override;
  /**
   * @brief Consumes a socket.
   * @param data The socket to consume.
   */
  void consume(Socket data) override;

  /**
   * @brief Handles an HTTP request.
   * @param httpRequest The HTTP request.
   * @param httpResponse The HTTP response.
   * @return True on success, false otherwise.
   */
  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Routes the HTTP request.
   * @param httpRequest The HTTP request.
   * @param httpResponse The HTTP response.
   * @return True if the request was routed successfully, false otherwise.
   */
  bool route(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Serves a "not found" response.
   * @param httpRequest The HTTP request.
   * @param httpResponse The HTTP response.
   * @return True if the response was sent successfully, false otherwise.
   */
  bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // HTTPCONNECTIONHANDLER_H
