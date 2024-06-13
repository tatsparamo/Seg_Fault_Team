// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>

#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include <string>
#include "Dispatcher.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Socket.hpp"
#include "Queue.hpp"
#include "Structs.hpp"

/**
 * @brief HttpDispatcher class handles the dispatching of HTTP requests and responses.
 *
 * This class inherits from the Dispatcher class and overrides methods to run the
 * execution thread, extract keys from data, and serve not found responses.
 */
class HttpDispatcher : public Dispatcher<std::string, reqRes_t> {
 public:
  /**
   * @brief Executes the HTTP dispatcher logic in its own execution thread.
   *
   * This method overrides the run method from the Dispatcher class and starts
   * the execution of the HTTP dispatcher logic.
   *
   * @return int Return value indicating the success or failure of the execution.
   */
  int run() override;
  /**
   * @brief Extracts the key from the provided data.
   *
   * This method overrides the extractKey method from the Dispatcher class and
   * extracts the key from the given reqRes_t data structure.
   *
   * @param data The reqRes_t data structure containing the request and response.
   * @return std::string The extracted key from the data.
   */
  std::string extractKey(const reqRes_t& data) const override;
  /**
   * @brief Serves a "Not Found" response.
   *
   * This method generates and sends a "Not Found" HTML response when the requested
   * resource is not available.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return bool True if the response was successfully sent, false otherwise.
   */
  bool serveNotFound(HttpRequest& httpRequest, HttpResponse&
    httpResponse) const;
};

#endif  // HTTPDISPATCHER_H
