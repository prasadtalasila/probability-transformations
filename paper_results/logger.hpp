#ifndef LOGGER
 #define LOGGER

#include "parameters.hpp"

#include <aloha/aloha.hpp>

#include <string>

namespace paper_results {
  class logger {
  public:
    logger(std::string file_name, std::string header);
    void operator()(std::string string);

  private:
    std::string path = paper_results::dir_path;
    aloha::aloha aloha;
  };
}

#endif
