#include "logger.hpp"
#include "collector.hpp"

/*
NOTE: The collector class is effectively singleton.
As a consequnece, this fake_logger also becomes a singleton.
*/
paper_results::logger::logger(
  [[maybe_unused]] std::string file_name,
  std::string header) {
  collector::store(header);
}

void paper_results::logger::operator()(
  std::string string) {
  collector::store(string);
}
