// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization

#ifdef WEBSERVER

#include "HttpServer.hpp"
#include "MainWebApp.hpp"
#include "FactWebApp.hpp"
#include "GoldWebApp.hpp"

// TODO(you): Register a signal handler for Ctrl+C and kill, and stop the server
// TODO(you): Make your signal handler to print the thread id running it

// entradas
// http://localhost:8080/fact
// http://localhost:8080/gold


/// Start the web server
int main(int argc, char* argv[]) {
  // Create the web server
  // TODO(you): server debe ser singleton
  // HttpServer& httpServer = HttpServer::getInstance();

  // Create the main web application for the homepage
  MainWebApp mainWebApp;
  // Create a factorization web application, and other apps if you want
  FactWebApp factWebApp;
  // Create a goldbach sums web application, and other apps if you want
  GoldWebApp goldWebApp;
  // Register the web application(s) with the web server
  // httpServer.chainWebApp(&mainWebApp);
  // httpServer.chainWebApp(&factWebApp);

  HttpServer::getInstance().chainWebApp(&mainWebApp);
  HttpServer::getInstance().chainWebApp(&factWebApp);
  HttpServer::getInstance().chainWebApp(&goldWebApp);
  //httpServer.chainWebApp(&goldWebApp);
  // Run the web server
  return HttpServer::getInstance().run(argc, argv);
}

#endif  // WEBSERVER
