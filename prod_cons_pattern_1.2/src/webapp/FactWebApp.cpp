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

void FactWebApp::stop() {
  // Stop producers, consumers, assemblers...
  // stop threads
  this->anaUri->waitToFinish();
  for (size_t i = 0 ; i < this->solvers.size(); i++){
    this->solvers[i]->waitToFinish();
  }
  this->ordenador->waitToFinish();
  this->creator->waitToFinish();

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

  // Unrecognized request
  return false;
}
