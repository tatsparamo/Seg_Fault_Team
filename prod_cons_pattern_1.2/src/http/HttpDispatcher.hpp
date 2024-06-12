// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>


#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include "Dispatcher.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Socket.hpp"
#include "Queue.hpp"
#include "Structs.hpp"

class HttpDispatcher : public Dispatcher<std::string, reqRes_t> {
 private:
 
 public:
 int run() override;
 // void consume(Socket data) override;
 std::string extractKey(const reqRes_t& data) const override;
 bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse) const ;

};
#endif  // HTTPCONNECTIONHANDLER_H
