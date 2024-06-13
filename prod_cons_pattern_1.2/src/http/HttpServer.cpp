// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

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

const char* const usage =
    "Usage: webserv [port] [handlers]\n"
    "\n"
    "  port        Network port to listen incoming HTTP requests, default "
    DEFAULT_PORT "\n"
    "  handlers    Number of connection handler threads\n";

HttpServer::HttpServer() {
  // /this->socketQueue = new Queue<Socket>();
}

HttpServer::~HttpServer() {
  // Deleting the connection handlers
 if(this->socketQueue){
  delete this->socketQueue;
 }
  for (size_t index = 0; index < numHandlers; ++index) {
   if(this->connections[index]){
    delete this->connections[index];
   }
  }
  if(this->dispatcher){
   delete this->dispatcher;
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
      // crear instancias
       this->socketQueue = new Queue<Socket>();

      this->connections.resize(this->numHandlers);

      for (size_t i = 0; i < this->numHandlers; i++) {
        this->connections[i] = new HttpConnectionHandler(nullptr, nullptr);
      }

      // instanciar dispatcher
      this->dispatcher = new HttpDispatcher();
      this->dispatcher->createOwnQueue();
      
      for (size_t i = 0; i < this->numHandlers; i++) {
        this->connections[i]->setConsumingQueue(this->socketQueue);
        //  setear cola de produccion
        this->connections[i]->setProducingQueue(
          this->dispatcher->getConsumingQueue());
      }
      // setear cola del dispatcher
      for (size_t i = 0; i < this->applications.size(); i++) {
        // registrar colas de apps
        this->dispatcher->registerRedirect(this->applications[i]->key
          , this->applications[i]->entranceQueue);
      }

      //  Iniciar threads
      for (size_t i = 0; i< this->numHandlers; i++) {
        this->connections[i]->startThread();
      }
      this->dispatcher->startThread();

      // Start waiting for connections
      this->listenForConnections(this->port);
      const NetworkAddress& address = this->getNetworkAddress();
      Log::append(Log::INFO, "webserver",
                  "Listening on " + address.getIP() + " port " +
                  std::to_string(address.getPort()));

      // Accept all client connections. The main process will get blocked
      // running this method and will not return. When HttpServer::stop() is
      // called from another execution thread, an exception will be launched
      // that stops the acceptAllConnections() invocation and enters in the
      // catch below. Then, the main thread can continue stopping apps,
      // finishing the server and any further cleaning it requires.
      this->acceptAllConnections();
    }
  } catch (const std::runtime_error& error) {
    std::cerr << "error: " << error.what() << std::endl;
  }

  // Finalize by stopping socket conditions
  this->finalServer();
  // If applications were started
  if (stopApps) {
    this->stopApps();
  }
 std::cerr << "salio " <<  std::endl;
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
  for (size_t index = 0; index < this->applications.size(); index++) {
    std::cerr << "Stopping app " << index << std::endl;
    this->applications[index]->stop();
    std::cerr << "apps " <<  std::endl;
    std::cerr << "App " << index << " stopped" << std::endl;
  }
  std::cerr << "All apps stopped" << std::endl;
}

// void HttpServer::stop() {
//   // Stop listening for incoming client connection requests. When stopListing()
//   this->stopListening();
// }

void HttpServer::stop() {
  this->stopListening();
//  throw std::runtime_error("Server stopped by signal");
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

  if (argc == 3) {
    this->port = argv[1];
    this->numHandlers = std::stoi(argv[2]);
  } else {
    this->numHandlers = std::thread::hardware_concurrency();
  }

  return true;
}

void HttpServer::handleClientConnection(Socket& client) {
  // Enqueue sockets
  this->socketQueue->enqueue(client);
}

// Method to finalize the server
void HttpServer::finalServer() {
  // Until the number of sockets sent by HttpServer
  reqRes condition;
  condition.active = 0;
 
  this->dispatcher->getConsumingQueue()->enqueue(condition);

  for (size_t index = 0; index < this->numHandlers; ++index) {
    // Wait for socket threads to finish
   this->connections[index]->getConsumingQueue()->enqueue(Socket());
  }
 
  this->dispatcher->waitToFinish();
  for (size_t index = 0; index < this->numHandlers; ++index) {
    // Wait for socket threads to finish
    this->connections[index]->waitToFinish();
  }
  std::cout << "All Threads close ..." << std::endl;
}
