// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>

// #ifndef GOLDANAURI_H
// #define GOLDANAURI_H

// // #include "Socket.hpp"
// #include "Queue.hpp"
// #include "HttpResponse.hpp"
// #include "HttpRequest.hpp"
// #include "Structs.hpp"
// #include "Assembler.hpp"
// #include "GoldSolver.hpp"

// /**
//  * @brief Base class for all web applications that can be registered with the
//  * web server.
//  *
//  * GoldAnaUri class handles the web application logic for processing and 
//  * responding to HTTP requests related to gold analysis. It inherits from 
//  * the Assembler class and overrides methods to run the application, 
//  * consume requests, and serve the homepage.
//  */
// class GoldAnaUri: public Assembler<reqRes_t, DataforQueue_gold> {

//  public:
//   /**
//    * @brief Runs the web application.
//    *
//    * This method overrides the run method from the Assembler class and 
//    * starts the consuming process.
//    *
//    * @return An integer representing the status of the run process.
//    */
//   int run() override;

//   /**
//    * @brief Consumes incoming HTTP requests.
//    *
//    * This method overrides the consume method from the Assembler class 
//    * and processes incoming HTTP requests, routing them to the appropriate 
//    * handler based on the request URI.
//    *
//    * @param data The incoming request and response data structure.
//    */
//   void consume(reqRes_t data) override;

//   /**
//    * @brief Serves the homepage.
//    *
//    * This method generates and sends the homepage HTML content in response 
//    * to an HTTP GET request for the homepage URI.
//    *
//    * @param httpRequest The HTTP request object.
//    * @param httpResponse The HTTP response object.
//    * @return A boolean indicating whether the response was successfully sent.
//    */
//   bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

//   std::vector<int64_t> extractNumbers(HttpRequest& httpRequest, HttpResponse& httpResponse);
//   void analizeUris(HttpRequest& httpRequest, HttpResponse& httpResponse);
//   std::string decodeURL(const std::string& url);
//   bool serveInvalidRequest(HttpResponse& httpResponse);

//  private:
//   /**
//    * @brief Extracts a key from the URI.
//    *
//    * This method extracts a specific key from the URI of the incoming HTTP 
//    * request. It identifies the key based on predefined URI prefixes.
//    *
//    * @param data The incoming request and response data structure.
//    * @return A string containing the extracted key.
//    */
//   std::string extractKey(const reqRes_t& data) const;
// };

// #endif  // GOLDANAURI_H
