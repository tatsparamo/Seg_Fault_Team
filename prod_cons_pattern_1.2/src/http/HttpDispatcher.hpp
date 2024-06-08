// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>


#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include <vector>
#include <string>
#include "Dispatcher.hpp"
#include "Socket.hpp"
#include "Queue.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "HttpApp.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"

class HttpDispatcher : public Dispatcher<std::string, reqRes_t> {
 private:
 

 
 public:
 int run() override;
 // void consume(Socket data) override;
 std::string extractKey(const reqRes_t& data) const override;


};
#endif  // HTTPCONNECTIONHANDLER_H
