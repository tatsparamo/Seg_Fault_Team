// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega,
// Isabella Rodriguez>
#ifndef GOLD_CREATOR_HTML_H
#define GOLD_CREATOR_HTML_H

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "GoldSolver.hpp"

class GoldCreatorHtml : public Consumer<std::vector<DataforQueue_gold>> {
  // All the copy methods are disabled
  DISABLE_COPY(GoldCreatorHtml);

 public:
  /// Constructor
  GoldCreatorHtml () = default;
  /// Destructor
  ~GoldCreatorHtml () = default;

  /// Consume the data in its own execution thread
  int run() override;

  /// Extract and process the gold data vector from the queue
  void consume(std::vector<DataforQueue_gold> goldVector) override;

 private:
  /**
   * @brief Generates the HTML response for the sums found
   * @param goldVector The vector of gold data
   * @param httpResponse The HTTP response object
   */
  bool generateHTMLResponse(std::vector<DataforQueue_gold> factVector, HttpResponse& httpResponse);
};

#endif  // FACT_CREATOR_HTML_H
