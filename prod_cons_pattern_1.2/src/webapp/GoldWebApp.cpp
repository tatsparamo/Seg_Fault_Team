// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>

// #include <algorithm>
// #include <cassert>
// #include <iostream>
// #include <regex>
// #include <stdexcept>
// #include <string>
// #include <numeric>
// #include <utility>

// #include "GoldWebApp.hpp"
// #include "HttpRequest.hpp"
// #include "HttpResponse.hpp"

// GoldWebApp::GoldWebApp() {}

// GoldWebApp::~GoldWebApp() {}

// void GoldWebApp::start() {
//   // TODO(you): Start producers, consumers, assemblers...
//   this->key = "gold";

//   // instanciar Analizador URI
//   this->anaUri = new GoldAnaUri();
//   this->anaUri->createOwnQueue();

//   //  Solvers
//   this->solvers.resize(std::thread::hardware_concurrency());
//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i] = new GoldSolver();
//     this->solvers[i]->createOwnQueue();  // cada solver cola propia
//     if (i > 0) {
//       this->solvers[i]->setConsumingQueue(this->solvers[0]->getConsumingQueue());
//     }
//   }

//   // instanciar Ordenador
//   this->ordenador = new GoldOrdenador();
//   this->ordenador->createOwnQueue();

//   // TODO: instanciar CreadorHtml
//   this->creator = new GoldCreatorHtml();
//   this->creator->createOwnQueue();

//   // comunicación Analizador URI -> Solvers
//   this->anaUri->setProducingQueue(this->solvers[0]->getConsumingQueue());

//   // comunicación Solvers -> Ordenador
//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i]->setProducingQueue(this->ordenador->getConsumingQueue());
//   }

//   // TODO: definir comunicación Ordenador
//   this->ordenador->setProducingQueue(this->creator->getConsumingQueue());
//   // TODO: definir comunicación CreadorHtml

//   // definir cola de entrada
//   this->entranceQueue = this->anaUri->getConsumingQueue();
  
//   // iniciar los hilos 
//   this->anaUri->startThread();

//   for (size_t i = 0 ; i < this->solvers.size(); i++) {
//     this->solvers[i]->startThread();
//   }

//   this->ordenador->startThread();
//   this->creator->startThread();
// }

// void GoldWebApp::stop() {
//   // TODO(you): Stop producers, consumers, assemblers...
//   for (size_t i = 0 ; i < this->solvers.size(); i++){
//     this->solvers[i]->waitToFinish();
//   }
// }

// bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
//                                    HttpResponse& httpResponse) {
//   // If the home page was asked
//   if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/gold") {
//     return this->serveHomepage(httpRequest, httpResponse);
//   }

//   // If the request starts with "Gold/" is for this web app
//   if (httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
//     return this->serveGoldbach(httpRequest, httpResponse);
//   }

//   // Unrecognized request
//   return false;
// }

// bool GoldWebApp::handleHttpRequest(HttpRequest& httpRequest,
//                                    HttpResponse& httpResponse) {
//   // If the home page was requested
//   if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/gold") {
//      // return this->serveHomepage(httpRequest, httpResponse);
//   }

//   // If the request starts with "gold/" it's for this web app
//   if (httpRequest.getURI().rfind("/gold/gold", 0) == 0) {
//     // return this->serveFactorization(httpRequest, httpResponse);
//   }

//   // Unrecognized request
//   return false;
// }
