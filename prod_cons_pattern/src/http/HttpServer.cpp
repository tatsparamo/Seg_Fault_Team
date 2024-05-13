// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <cassert>
#include <stdexcept>
#include <string>

#include "HttpApp.hpp"
#include "HttpServer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"
#include "Socket.hpp"
#include "HttpConnectionHandler.hpp"

// TODO(you): Implement connection handlers argument
const char* const usage =
  "Usage: webserv [port] [handlers]\n"
  "\n"
  "  port        Network port to listen incoming HTTP requests, default "
    DEFAULT_PORT "\n"
  "  handlers     Number of connection handler theads\n";

HttpServer::HttpServer(){
}

HttpServer::~HttpServer() {
  // eleminacion de los connections handlers
  for (int index = 0; index < connectionCount; ++index) {
    delete(this->connections[index]); 
  }
}

HttpServer& HttpServer::getInstance() {
  static HttpServer httpServer;
  return httpServer;
}

void HttpServer::listenForever(const char* port) {
  return TcpServer::listenForever(port);
}

void HttpServer::chainWebApp(HttpApp* application) {
  assert(application);
  this->applications.push_back(application);
}

int HttpServer::run(int argc, char* argv[]) {
  bool stopApps = false;
  try {
    if (this->analyzeArguments(argc, argv)) {
      // Start the log service
      Log::getInstance().start();

      // Start all web applications
      this->startApps();
      stopApps = true;

      // Crear instancias de la cadena de produccion 
      // TODO resize del vector de HttpConnectionHandler
      this->applications.reserve(this->connectionCount);
      // this->connections.resize(this->connectionCount);
      // TODO crear las instancias de HttpConnectionHandler (dentro de un for)
      // TODO setear la consumingQueue de cada HttpConnectionHandler
      for (int index = 0 ;  index < this->connectionCount ; index++) {
        this->connections.push_back(new HttpConnectionHandler
          (&this->applications, &this->consumingQueue));
        
       // inicializa el thread? 
       this->connections[index]->startThread();
      }

      // TODO start todo los threads


      // Start waiting for connections
      // TODO(you): Log the main thread id
      this->listenForConnections(this->port);
      const NetworkAddress& address = this->getNetworkAddress();
      Log::append(Log::INFO, "webserver", "Listening on " + address.getIP()
        + " port " + std::to_string(address.getPort()));

      // Accept all client connections. The main process will get blocked
      // running this method and will not return. When HttpServer::stop() is
      // called from another execution thread, an exception will be launched
      // that stops the acceptAllConnections() invocation and enters in the
      // catch below. Then, the main thread can continue stopping apps,
      /// finishing the server and any further cleaning it requires.
      this->acceptAllConnections();
    }
  } catch (const std::runtime_error& error) {
    std::cerr << "error: " << error.what() << std::endl;
    // TODO finalizar los HttpConnectionHandler enviando una condición de parada
    // TODO la condición de parada en un Socket()
  }

  // finaliza con la condiicion de parada de los socket
  this->finalServer();
  // If applications were started
  if (stopApps) {
    this->stopApps();
  }

  // Stop the log service
  Log::getInstance().stop();
  return EXIT_SUCCESS;
}


void HttpServer::startApps() {
  for (size_t index = 0; index < this->applications.size(); ++index) {
    this->applications[index]->start();
  }
}

void HttpServer::stopApps() {
  // Stop web applications. Give them an opportunity to clean up
  for (size_t index = 0; index < this->applications.size(); ++index) {
    this->applications[index]->stop();
  }
}

void HttpServer::stop() {
  // Stop listening for incoming client connection requests. When stopListing()
  // method is called -maybe by a secondary thread-, the web server -running
  // by the main thread- will stop executing the acceptAllConnections() method.
  this->stopListening();
}

bool HttpServer::analyzeArguments(int argc, char* argv[]) {
  // Traverse all arguments
  for (int index = 1; index < argc; ++index) {
    const std::string argument = argv[index];
    if (argument.find("help") != std::string::npos) {
      std::cout << usage;
      return false;
    }
  }

  if (argc == 2) {
    this->port = argv[1];
  }

  if(argc == 3) {
    this->port = argv[1];
    this->connectionCount = std::stoi(argv[2]);
  } else {
    this->connectionCount = std::thread::hardware_concurrency();
  }

  return true;
}

void inline HttpServer::handleClientConnection(Socket& client) {
  // TODO encolar los Sockets
  // TODO mover todo el codigo de abajo a HttpConnectionHandler
  // TODO(you): Move following loop to a consumer HttpConnectionHandler class
  this->consumingQueue.enqueue(client);

}

// metodo para finalizar el servidor
void HttpServer::finalServer(){
  // hasta la cantidad de sockets que envia httpserver
  for (int index = 0; index < this->connectionCount; ++index){
    this->consumingQueue.enqueue(Socket());
  }

  for (int index = 0; index < this->connectionCount; ++index) {
    // wait de los threads de sockets
    this->connections[index]->waitToFinish();  
    std::cout << "Threads subprocess close ..." << std::endl;
  }
  std::cout << "All Threads close ..." << std::endl;

}
