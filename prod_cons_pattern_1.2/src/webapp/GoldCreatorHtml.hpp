// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#ifndef GOLD_CREATOR_HTML_H
#define GOLD_CREATOR_HTML_H

#include <vector>

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "GoldSolver.hpp"

/**
 * @brief GoldCreatorHtml class handles the logic for generating HTML responses
 * based on Goldbach sum calculations.
 *
 * This class inherits from the Consumer class and overrides methods to run the 
 * execution thread, consume data, and generate HTML responses.
 */
class GoldCreatorHtml : public Consumer<std::vector<DataforQueue_gold>> {
  // All the copy methods are disabled
  DISABLE_COPY(GoldCreatorHtml);

 public:
  /**
   * @brief Constructor
   */
  GoldCreatorHtml() = default;

  /**
   * @brief Destructor
   */
  ~GoldCreatorHtml() = default;

  /**
   * @brief Executes the GoldCreatorHtml logic in its own execution thread.
   *
   * This method overrides the run method from the Consumer class and starts 
   * the execution of the GoldCreatorHtml logic.
   *
   * @return int Return value indicating the success or failure of the execution.
   */
  int run() override;

  /**
   * @brief Consumes and processes the provided vector of Goldbach sum data.
   *
   * This method overrides the consume method from the Consumer class and 
   * processes the provided vector of Goldbach sum data.
   *
   * @param goldVector The vector of Goldbach sum data to be consumed.
   */
  void consume(std::vector<DataforQueue_gold> goldVector) override;

 private:
  /**
   * @brief Generates the HTML response for the sums found.
   *
   * This method generates the HTML content based on the provided vector of 
   * Goldbach sum data and populates the given HTTP response object with the 
   * generated HTML content.
   *
   * @param goldVector The vector of Goldbach sum data.
   * @param httpResponse The HTTP response object to be populated with the HTML content.
   * @return bool True if the HTML response was successfully generated, false otherwise.
   */
  bool generateHTMLResponse(std::vector<DataforQueue_gold> goldVector,
    HttpResponse& httpResponse);
};

#endif  // GOLD_CREATOR_HTML_H
