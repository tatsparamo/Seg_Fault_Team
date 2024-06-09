// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
/**
 * @file HttpServer.hpp
 * @brief Defines the HttpServer class which implements a minimalist web server.
 * @authors Tatiana Paramo, Giuliana Oterga, Andres Murillo, Isabella Rodriguez
 * @date 05/2024
 */
#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <vector>
#include "TcpServer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "HttpServer.hpp"
#include "Socket.hpp"
#include "HttpConnectionHandler.hpp"
#include "HttpDispatcher.hpp"
#include "Queue.hpp"



class HttpConnectionHandler;
class HttpApp;

#define DEFAULT_PORT "8080"


/**
@brief Implements a minimalist web server.

A web server is a software that listens for client connections,
accept them, waits for requests of resources, and answers the requests. All
communication with clients are following the rules of the HTTP (HyperText
Transfer Protocol).

A HttpServer is a stand-alone object, you do not require to inherit a class.
A web server should be a generic software that may be used for many
applications. A web application is a piece of software that deals with a
specific domain, e.g: a marble shop, a video game, a newspaper, and so on.
Your HttpServer can be connected with an arbitrary number of web
applications. The following code shows how the server can answer requests
of two different applications, one for lottery results and other for pets.

```cpp
int main(int argc, char* argv[]) {
  // Create the web server
  HttpServer httpServer;
  // Create some web applications
  LotteryWebApp lotteryWebApp;
  PetsWebApp petsWebApp;
  // Register the web application(s) with the web server
  httpServer.chainWebApp(&lotteryWebApp);
  httpServer.chainWebApp(&petsWebApp);
  // Start the web server
  return httpServer.run(argc, argv);
}
```

In the previous code, when a request arrives, the server asks the lottery
application to examine the request. The lottery application will study the
HttpRequest fields (e.g: URI) to determine if the request is about lottery.
In such case, the web application returns true to the server indicating it
managed the request. If the application returns false, indicates the server
that the request was not intended for the lottery application, and the server
repeats the process with the following application in the chain: the pets
application. If no application manages the request, a 404 Not-found response
is sent to the client.
*/
class HttpServer : public TcpServer {
  DISABLE_COPY(HttpServer);

 protected:
  /// Lookup criteria for searching network information about this host
  struct addrinfo hints;
  // numero de hilos
  size_t numHandlers;
  /// TCP port where this web server will listen for connections
  const char* port = DEFAULT_PORT;
  /// Chain of registered web applications. Each time an incoming HTTP request
  /// is received, the request is provided to each application of this chain.
  /// If an application detects the request is for it, the application will
  /// call the httpResponse.send() and the chain stops. If no web app serves
  /// the request, the not found page will be served.

  /// Vector used for client applications
  std::vector<HttpApp*> applications;
  /// Queue used for storing incoming client connections

  // Queue<Socket> consumingQueue;
  
  /// Number of connection handler threads
  int connectionCount;
  /// Queue for storing sockets
  Queue<Socket>* socketQueue;
  /// Vector of HttpConnectionHandler instances
  std::vector<HttpConnectionHandler*> connections;

  // TODO: Dispatcher
  HttpDispatcher* dispatcher;

  /// Analyze the command line arguments
  /// @return true if program can continue execution, false otherwise
  bool analyzeArguments(int argc, char* argv[]);
  /// Start all registered applications, given them a chance to build their
  /// data structures just before starting to run
  void startApps();
  /// Stop all running applications, given them a chance to clean their data
  /// structures
  void stopApps();
  /// This method is called each time a client connection request is accepted.
  void inline handleClientConnection(Socket& client) override;

 public:
  /// Registers a web application to the chain
  void chainWebApp(HttpApp* application);
  /// Start the web server for listening client connections and HTTP requests
  int run(int argc, char* argv[]);
  /// Stop the web server. The server may stop not immediately. It will stop
  /// for listening further connection requests at once, but pending HTTP
  /// requests that are enqueued will be allowed to finish
  void stop();
  /// Infinetelly listen for client connection requests and accept all of them.
  /// For each accepted connection request, the virtual onConnectionAccepted()
  /// will be called. Inherited classes must override that method
   /**
   * @brief Infinitely listen for client connection requests and accept all of them.
   * For each accepted connection request, the acceptAllConnections()
   * will be called. Inherited classes must override that method.
   * @param port The port number to listen on.
   */
  void listenForever(const char* port);

  /**
   * @brief Gets the instance of HttpServer.
   * @return The instance of HttpServer.
   */
  static HttpServer& getInstance();
  /// Method to finalize the server
  void finalServer();

 private:
  /// Constructor
  HttpServer();
  /// Destructor
  ~HttpServer();
};

#endif  // HTTPSERVER_H
