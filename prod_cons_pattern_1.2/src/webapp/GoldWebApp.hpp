// // Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// // Isabella Rodriguez>
// /**
//  * @file GoldWebApp.hpp
//  * @brief Header file for the FactWebApp class, a web application that calculates prime factors.
//  * @authors Andres Murillo, Tatiana Paramo,
//  *          Giuliana Ortega, Isabella Rodriguez
//  */

// #ifndef GOLDWEBAPP_HPP
// #define GOLDWEBAPP_HPP

// #include <vector>
// #include <string>
// #include <utility>
// #include "HttpApp.hpp"
// #include "GoldAnaUri.hpp"
// #include "GoldSolver.hpp"
// #include "GoldBachSolver.hpp"
// #include "GoldOrdenador.hpp"
// #include "GoldCreatorHtml.hpp"

// /**
//  * @brief A web application that calculates Goldbach sums.
//  */
// class GoldWebApp : public HttpApp {
//   /// Objects of this class cannot be copied
//   DISABLE_COPY(GoldWebApp);

//  public:
//   GoldAnaUri* anaUri;
//   std::vector<GoldSolver*> solvers;
//   GoldOrdenador * ordenador;
//   GoldCreatorHtml * creator;
//   /// Instance of GoldBachSolver to calculate Goldbach sums
//   GoldBachSolver goldbachObj;
//   /**
//    * @brief Constructor for GoldWebApp.
//    */
//   GoldWebApp();

//   /**
//    * @brief Destructor for GoldWebApp.
//    */
//   ~GoldWebApp();

//   /**
//    * @brief Called by the web server when the server is started.
//    */
//   void start() override;

//   /**
//    * @brief Handles HTTP requests.
//    * 
//    * @param httpRequest The HTTP request object.
//    * @param httpResponse The HTTP response object.
//    * @return true If this application handled the request, false otherwise.
//    */
//   bool handleHttpRequest(HttpRequest& httpRequest,
//     HttpResponse& httpResponse) override;

//   /**
//    * @brief Called when the web server stops, allowing the web application to clean up and finish.
//    */
//   void stop() override;

//  protected:
//   /**
//    * @brief Serves the homepage.
//    * 
//    * @param httpRequest The HTTP request object.
//    * @param httpResponse The HTTP response object.
//    * @return true If the homepage was served successfully, false otherwise.
//    */
//   bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

//   /**
//    * @brief Handles HTTP requests that start with "/gold".
//    * 
//    * @param httpRequest The HTTP request object.
//    * @param httpResponse The HTTP response object.
//    * @return true If the Goldbach calculation was handled, false otherwise.
//    */
//   bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse);

//   /**
//    * @brief Sets up an HTTP response with an error message for invalid requests.
//    * 
//    * @param httpResponse The HTTP response object.
//    * @return true If the response is sent successfully, false otherwise.
//    */
//   bool serveGoldInvalidRequest(HttpResponse& httpResponse);

//   /**
//    * @brief Extracts and decodes the numbers from the HTTP request.
//    * 
//    * @param httpRequest The HTTP request object.
//    * @param httpResponse The HTTP response object.
//    * @return A string containing the decoded numbers.
//    */
//   std::string extractNumbers(HttpRequest& httpRequest, HttpResponse&
//     httpResponse);

//   /**
//    * @brief Calculates Goldbach sums for a given list of numbers.
//    * 
//    * @param numbers A vector of numbers for which to calculate Goldbach sums.
//    * @return A vector of vectors containing the Goldbach sums.
//    */
//   std::vector<std::vector<int64_t>> calculateGoldbach(std::vector<int64_t>
//      numbers);

//   /**
//    * @brief Prints the Goldbach sums results in the HTTP response.
//    * 
//    * @param goldbachResults A vector of vectors containing the Goldbach sums.
//    * @param numbers The original numbers provided in the request.
//    * @param httpResponse The HTTP response object.
//    */
//   void printGoldbach(std::vector<std::vector<int64_t>> goldbachResults,
//                      std::vector<int64_t> numbers, HttpResponse& httpResponse);
// };

// #endif  // GOLDWEBAPP_HPP
