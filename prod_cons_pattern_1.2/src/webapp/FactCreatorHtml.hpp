// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, Giuliana Ortega
// Isabella Rodriguez>
#ifndef FACT_CREATOR_HTML_H
#define FACT_CREATOR_HTML_H

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Structs.hpp"
#include "Assembler.hpp"
#include "FactSolver.hpp"

class FactCreatorHtml : public Consumer<std::vector<DataforQueue_fact>> {
  // All the copy methods are disabled
  DISABLE_COPY(FactCreatorHtml);

 public:
  /// Constructor
  FactCreatorHtml () = default;
  /// Destructor
  ~FactCreatorHtml () = default;

  /// Consume the data in its own execution thread
  int run() override;

  /// Extract and process the fact data vector from the queue
  void consume(std::vector<DataforQueue_fact> factVector) override;

 private:
  /**
   * @brief Generates the HTML response for the factored numbers
   * @param factVector The vector of fact data
   * @param httpResponse The HTTP response object
   */
  bool generateHTMLResponse(std::vector<DataforQueue_fact> factVector, HttpResponse& httpResponse);
};

#endif  // FACT_CREATOR_HTML_H
