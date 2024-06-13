// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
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
#include "HttpServer.hpp"
FactWebApp::FactWebApp() { }

FactWebApp::~FactWebApp() {
//  Solo liberar si los punteros no son nullptr (evitar doble liberación)
  if (this->entranceQueue) {
    delete this->entranceQueue;
  }
  if (this->creator) {
    delete this->creator;
  }
  if (this->ordenador) {
    delete this->ordenador;
  }
  for (int64_t i = 0; i < static_cast<int64_t> (this->solvers.size()); i++) {
    if (this->solvers[i]) {
      delete this->solvers[i];
    }
  }
  if (this->anaUri) {
    delete this->anaUri;
  }
}


void FactWebApp::start() {
  // Start producers, consumers, assemblers...
  this->key = "fact";
  this->entranceQueue = new Queue<reqRes>;
  size_t cantidadT = std::thread::hardware_concurrency();
  // instanciar Analizador URI
  this->anaUri = new FactAnaUri();
  this->anaUri->setConsumingQueue(this->entranceQueue);
  // instanciar Ordenador
  this->ordenador = new FactOrdenador();
  this->ordenador->createOwnQueue();
  // instanciar CreadorHtml
  this->creator = new FactCreatorHtml();
  this->creator->createOwnQueue();
  //  Solvers
  this->solvers.resize(cantidadT);
  for (size_t i = 0 ; i < cantidadT; i++) {
    this->solvers[i] = new FactSolver();
    if (i > 0) {
      this->solvers[i]->setConsumingQueue(this->solvers[0]->
        getConsumingQueue());
    } else  {
      this->solvers[i]->createOwnQueue();
    }
  }
  // comunicación Analizador URI -> Solvers
  this->anaUri->setProducingQueue(this->solvers[0]->getConsumingQueue());
  // definir cola de entrada
  this->entranceQueue = this->anaUri->getConsumingQueue();
  // comunicación Solvers -> Ordenador
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i]->setProducingQueue(this->ordenador->getConsumingQueue());
  }
  // definir comunicación Ordenador/ Creator
  this->ordenador->setProducingQueue(this->creator->getConsumingQueue());
  // iniciar los hilos
  this->anaUri->startThread();
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i]->startThread();
  }
  this->ordenador->startThread();
  this->creator->startThread();
}

void FactWebApp::stop() {
  std::cout << "FactWebApp::stop() called" << std::endl;

  reqRes emptycondition;
  emptycondition.active = 0;
  DataforQueue_fact emptyfact;
  emptyfact.active = 0;

  if (this->anaUri && this->anaUri->getConsumingQueue()) {
    this->anaUri->getConsumingQueue()->enqueue(emptycondition);
  }
  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i] && this->solvers[i]->getConsumingQueue()) {
      this->solvers[i]->getConsumingQueue()->enqueue(emptyfact);
    }
  }
  if (this->ordenador && this->ordenador->getConsumingQueue()) {
    this->ordenador->getConsumingQueue()->enqueue(emptyfact);
  }
  if (this->creator && this->creator->getConsumingQueue()) {
    this->creator->getConsumingQueue()->enqueue(std::
      vector<DataforQueue_fact>());
  }
  if (this->anaUri) {
    this->anaUri->waitToFinish();
  }
  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i]) {
      this->solvers[i]->waitToFinish();
    }
  }
  if (this->ordenador) {
    this->ordenador->waitToFinish();
  }
  if (this->creator) {
    this->creator->waitToFinish();
  }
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
  if  (httpResponse.getBodyLength())  {
    // If the request starts with "fact/" it's for this web app
  }
  // Unrecognized request
  return false;
}
