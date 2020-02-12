#ifndef LOGGER
 #define LOGGER

#include <string>

#include <aloha/aloha.hpp>

namespace paper_results {
  class logger {
  public:
      logger(std::string file_name, std::string header);
      //void data(std::string str);
      void operator()(std::string string);

  private:
    //to be read from json file???
    std::string path = "./paper_results/logs/";
      aloha::aloha aloha;
  };
}

#endif
