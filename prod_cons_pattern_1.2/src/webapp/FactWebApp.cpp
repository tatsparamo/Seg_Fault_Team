// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <numeric>
#include <utility>

#include "FactWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"


FactWebApp::FactWebApp() {}

FactWebApp::~FactWebApp() {
  if (this->entranceQueue) {
    delete this->entranceQueue;
    this->entranceQueue = nullptr;
  }
  if (this->creator) {
    delete this->creator;
    this->creator = nullptr;
  }
  if (this->ordenador) {
    delete this->ordenador;
    this->ordenador = nullptr;
  }
  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i]) {
      delete this->solvers[i];
      this->solvers[i] = nullptr;
    }
  }
  if (this->anaUri) {
    delete this->anaUri;
    this->anaUri = nullptr;
  }
  std::cout << "FactWebApp destructor called" << std::endl;
}


void FactWebApp::start() {
  // Start producers, consumers, assemblers...
  
  // el key
  // si da error corregir con otro fact
  this->key = "fact";

  // instanciar Analizador URI
  this->anaUri = new FactAnaUri();
  this->anaUri->createOwnQueue();
  
  //  Solvers
  this->solvers.resize(std::thread::hardware_concurrency());
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i] = new FactSolver();
    this->solvers[i]->createOwnQueue();  // Asegurarse de que cada solver tenga su propia cola
    if (i > 0) {
      this->solvers[i]->setConsumingQueue(this->solvers[0]->getConsumingQueue());
    }
  }

  // instanciar Ordenador
  this->ordenador = new FactOrdenador();
  this->ordenador->createOwnQueue();

  // instanciar CreadorHtml
  this->creator = new FactCreatorHtml();
  this->creator->createOwnQueue();
  // comunicación Analizador URI -> Solvers
  this->anaUri->setProducingQueue(this->solvers[0]->getConsumingQueue());

  // comunicación Solvers -> Ordenador
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i]->setProducingQueue(this->ordenador->getConsumingQueue());
  }

  // definir comunicación Ordenador/ Creator
  this->ordenador->setProducingQueue(this->creator->getConsumingQueue());

  // definir cola de entrada
  this->entranceQueue = this->anaUri->getConsumingQueue();
  
  // iniciar los hilos 
  this->anaUri->startThread();
  
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i]->startThread();
  }

  this->ordenador->startThread();
  this->creator->startThread();


}

// void FactWebApp::stop() {
//   // Stop producers, consumers, assemblers...
//   // stop threads
//   std::cout << "stop ..." << std::endl;

//   reqRes emptycondition;
//   emptycondition.active = 0;
//   DataforQueue_fact emptyfact;
//   emptyfact.active = 0;

//   this->anaUri->getConsumingQueue()->enqueue(emptycondition);

//   for (size_t i = 0 ; i < this->solvers.size(); i++){
//     this->solvers[i]->getConsumingQueue()->enqueue(emptyfact);
//   }
//   this->ordenador->getConsumingQueue()->enqueue(emptyfact);

//   this->creator->getConsumingQueue()->enqueue(
//     std::vector<DataforQueue_fact>());

//   this->anaUri->waitToFinish();

//   for (size_t i = 0 ; i < this->solvers.size(); i++){
//     this->solvers[i]->waitToFinish();
//   }

//   this->ordenador->waitToFinish();
 
//   this->creator->waitToFinish();
  
//   std::cout << "finstop ..." << std::endl;
// }

void FactWebApp::stop() {
  std::cout << "FactWebApp::stop() called" << std::endl;

  reqRes emptycondition;
  emptycondition.active = 0;
  DataforQueue_fact emptyfact;
  emptyfact.active = 0;

  // Enqueue stop signals
  this->anaUri->getConsumingQueue()->enqueue(emptycondition);
  std::cout << "FactWebApp::stop() enqueued stop signal to anaUri" << std::endl;

  for (size_t i = 0; i < this->solvers.size(); i++) {
    this->solvers[i]->getConsumingQueue()->enqueue(emptyfact);
    std::cout << "FactWebApp::stop() enqueued stop signal to solver " << i << std::endl;
  }

  this->ordenador->getConsumingQueue()->enqueue(emptyfact);
  std::cout << "FactWebApp::stop() enqueued stop signal to ordenador" << std::endl;

  this->creator->getConsumingQueue()->enqueue(std::
    vector<DataforQueue_fact>());
  std::cout << "FactWebApp::stop() enqueued stop signal to creator" << std::endl;

  // Wait for threads to finish
  this->anaUri->waitToFinish();
  std::cout << "FactWebApp::stop() anaUri thread finished" << std::endl;

  for (size_t i = 0; i < this->solvers.size(); i++) {
    this->solvers[i]->waitToFinish();
    std::cout << "FactWebApp::stop() solver thread " << i << " finished" << std::endl;
  }

  this->ordenador->waitToFinish();
  std::cout << "FactWebApp::stop() ordenador thread finished" << std::endl;

  this->creator->waitToFinish();
  std::cout << "FactWebApp::stop() creator thread finished" << std::endl;

  std::cout << "FactWebApp::stop() completed" << std::endl;
}


bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse) {
  // If the home page was requested
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/fact") {
     // return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "fact/" it's for this web app
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    // return this->serveFactorization(httpRequest, httpResponse);
  }
  // if(httpResponse.getBodyLength()){

  // }
  // Unrecognized request
  return false;
}
