#pragma once

#include <string>

#include <aloha/aloha.hpp>

namespace paper_results {
  class logger {
  public:
      logger(std::string file_name, std::string header);
      void data(std::string str);
      void operator()(std::string string);

  private:
    //to be read from json file???
    std::string path = "./paper_results/logs/";
      aloha::aloha aloha;
  };
}

paper_results::logger::logger(std::string file_name, std::string header) {
  aloha = aloha::aloha {path + file_name};
  aloha.data(header);
}

void paper_results::logger::operator()(std::string string) {
  aloha.data(string);
}
