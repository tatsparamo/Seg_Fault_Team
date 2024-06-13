// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
/**
 * @file FactCreatorHtml.hpp
 * @brief Declares the FactCreatorHtml class that extends from Consumer.
 * 
 * @copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
 * Isabella Rodriguez>
 */

#ifndef FACT_CREATOR_HTML_H
#define FACT_CREATOR_HTML_H

#include <vector>

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "FactSolver.hpp"

/**
 * @class FactCreatorHtml
 * @brief Class that handles the creation of HTML responses based on factored data.
 * 
 * This class inherits from Consumer and is responsible for processing vectors
 * of factored data to generate appropriate HTML responses.
 */
class FactCreatorHtml : public Consumer<std::vector<DataforQueue_fact>> {
  // All the copy methods are disabled
  DISABLE_COPY(FactCreatorHtml);

 public:
  /**
   * @brief Constructor of the FactCreatorHtml class.
   */
  FactCreatorHtml() = default;

  /**
   * @brief Destructor of the FactCreatorHtml class.
   */
  ~FactCreatorHtml() = default;

  /**
   * @brief Executes the consumer logic in its own execution thread.
   * @return int Return value indicating the success or failure of the execution.
   */
  int run() override;

  /**
   * @brief Extracts and processes the factored data vector from the queue.
   * @param factVector Vector of factored data to be consumed.
   */
  void consume(std::vector<DataforQueue_fact> factVector) override;

 private:
  /**
   * @brief Generates the HTML response for the factored numbers.
   * @param factVector The vector of fact data.
   * @param httpResponse The HTTP response object.
   * @return true If the HTML response generation was successful.
   * @return false If the HTML response generation failed.
   */
  bool generateHTMLResponse(std::vector<DataforQueue_fact> factVector,
    HttpResponse& httpResponse);
};

#endif  // FACT_CREATOR_HTML_H
