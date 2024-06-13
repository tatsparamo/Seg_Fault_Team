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

FactWebApp::FactWebApp() {
}

FactWebApp::~FactWebApp() {
//  Solo liberar si los punteros no son nullptr (evitar doble liberación)
  if (this->entranceQueue) {
    delete this->entranceQueue;
    std::cout << "FactWebApp destructor deleted entranceQueue" << std::endl;
  }
  if (this->creator) {
    delete this->creator;
    std::cout << "FactWebApp destructor deleted creator" << std::endl;
  }
  if (this->ordenador) {
    delete this->ordenador;
    std::cout << "FactWebApp destructor deleted ordenador" << std::endl;
  }
  for (int64_t i = 0; i < static_cast<int64_t> (this->solvers.size()); i++) {
    if (this->solvers[i]!= nullptr) {
      delete this->solvers[i];
      std::cout << "FactWebApp destructor deleted solver " << i << std::endl;
    }
  }
  if (this->anaUri) {
    delete this->anaUri;
    std::cout << "FactWebApp destructor deleted anaUri" << std::endl;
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
  this->entranceQueue = new Queue<reqRes>;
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
  std::cout << "FactWebApp::stop() called" << std::endl;

  reqRes emptycondition;
  emptycondition.active = 0;
  DataforQueue_fact emptyfact;
  emptyfact.active = 0;

  if (this->anaUri && this->anaUri->getConsumingQueue()) {
    this->anaUri->getConsumingQueue()->enqueue(emptycondition);
    std::cout << "FactWebApp::stop() enqueued stop signal to anaUri" << std::endl;
  }

  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i] && this->solvers[i]->getConsumingQueue()) {
      this->solvers[i]->getConsumingQueue()->enqueue(emptyfact);
      std::cout << "FactWebApp::stop() enqueued stop signal to solver " << i << std::endl;
    }
  }

  if (this->ordenador && this->ordenador->getConsumingQueue()) {
    this->ordenador->getConsumingQueue()->enqueue(emptyfact);
    std::cout << "FactWebApp::stop() enqueued stop signal to ordenador" << std::endl;
  }

  if (this->creator && this->creator->getConsumingQueue()) {
    this->creator->getConsumingQueue()->enqueue(std::vector<DataforQueue_fact>());
    std::cout << "FactWebApp::stop() enqueued stop signal to creator" << std::endl;
  }

  if (this->anaUri) {
    this->anaUri->waitToFinish();
    std::cout << "FactWebApp::stop() anaUri thread finished" << std::endl;
  }

  for (size_t i = 0; i < this->solvers.size(); i++) {
    if (this->solvers[i]) {
      this->solvers[i]->waitToFinish();
      std::cout << "FactWebApp::stop() solver thread " << i << " finished" << std::endl;
    }
  }

  if (this->ordenador) {
    this->ordenador->waitToFinish();
    std::cout << "FactWebApp::stop() ordenador thread finished" << std::endl;
  }

  if (this->creator) {
    this->creator->waitToFinish();
    std::cout << "FactWebApp::stop() creator thread finished" << std::endl;
  }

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
