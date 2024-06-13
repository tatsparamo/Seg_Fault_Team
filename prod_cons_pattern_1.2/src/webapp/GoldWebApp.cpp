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

#include "GoldWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

GoldWebApp::GoldWebApp() {}

GoldWebApp::~GoldWebApp() {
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

void GoldWebApp::start() {
  //  Start producers, consumers, assemblers...
  this->key = "gold";
  this->entranceQueue = new Queue<reqRes>;
  size_t cantidadT = std::thread::hardware_concurrency();
  // instanciar Analizador URI
  this->anaUri = new GoldAnaUri();
  this->anaUri->setConsumingQueue(this->entranceQueue);
  // instanciar Ordenador
  this->ordenador = new GoldOrdenador();
  this->ordenador->createOwnQueue();
  // instanciar CreadorHtml
  this->creator = new GoldCreatorHtml();
  this->creator->createOwnQueue();
  //  Solvers
  this->solvers.resize(cantidadT);
  for (size_t i = 0 ; i < cantidadT; i++) {
    this->solvers[i] = new GoldSolver();
    if (i > 0) {
      this->solvers[i]->setConsumingQueue(this->solvers[0]->
        getConsumingQueue());
    } else {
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
  // definir comunicación Ordenador
  this->ordenador->setProducingQueue(this->creator->getConsumingQueue());
  // iniciar los hilos
  this->anaUri->startThread();
  for (size_t i = 0 ; i < this->solvers.size(); i++) {
    this->solvers[i]->startThread();
  }
  this->ordenador->startThread();
  this->creator->startThread();
}

void GoldWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
  std::cout << "GoldWebApp::stop() called" << std::endl;

  reqRes emptycondition;
  emptycondition.active = 0;
  DataforQueue_gold emptygold;
  emptygold.active = 0;

  if (this->anaUri && this->anaUri->getConsumingQueue()) {
    this->anaUri->getConsumingQueue()->enqueue(emptycondition);
  }

  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i] && this->solvers[i]->getConsumingQueue()) {
      this->solvers[i]->getConsumingQueue()->enqueue(emptygold);
    }
  }

  if (this->ordenador && this->ordenador->getConsumingQueue()) {
    this->ordenador->getConsumingQueue()->enqueue(emptygold);
  }

  if (this->creator && this->creator->getConsumingQueue()) {
    this->creator->getConsumingQueue()->enqueue(std::
      vector<DataforQueue_gold>());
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

bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse) {
  // If the home page was asked
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/gold") {
    // return this->serveHomepage(httpRequest, httpResponse);
  }
  // If the request starts with "Gold/" is for this web app
  if (httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
    // return this->serveGoldbach(httpRequest, httpResponse);
  }
  if  (httpResponse.getBodyLength()) {
    // Unrecognized request
  }
  return false;
}
