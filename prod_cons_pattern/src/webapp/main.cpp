// Copyright 2021 Jeisson Hidalgo-Cespedes. University of Costa Rica. CC BY 4.0
// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega, Isabella Rodriguez>
// Serial web server's initial code for parallelization

#ifdef WEBSERVER

#include "HttpServer.hpp"
#include "MainWebApp.hpp"
#include "FactWebApp.hpp"
#include "GoldWebApp.hpp"
#include <csignal>
#include <iostream>


// TODO(you): Register a signal handler for Ctrl+C and kill, and stop the server
// TODO(you): Make your signal handler to print the thread id running it

// Signal handling function
void signal_handler(int signal) {
  std::cout << "Ctrl+C held down. Coming out...("<< signal <<")"<< std::endl;
  HttpServer::getInstance().stop();
}

/// Start the web server
int main(int argc, char* argv[]) {
  // Create the web server
  // TODO(you): server must be singleton

  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  // Create the main web application for the homepage
  MainWebApp mainWebApp;
  // Create a factorization web application, and other apps if you want
  FactWebApp factWebApp;
  // Create a goldbach sums web application, and other apps if you want
  GoldWebApp goldWebApp;
  // Register the web application(s) with the web server

  HttpServer::getInstance().chainWebApp(&mainWebApp);
  HttpServer::getInstance().chainWebApp(&factWebApp);
  HttpServer::getInstance().chainWebApp(&goldWebApp);
  // Run the web server
  return HttpServer::getInstance().run(argc, argv);
}

#endif  // WEBSERVER