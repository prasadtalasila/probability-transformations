#include "logger.hpp"

paper_results::logger::logger(std::string file_name, std::string header) {
  aloha = aloha::aloha {path + file_name};
  aloha.data(header);
}

void paper_results::logger::operator()(std::string string) {
  aloha.data(string);
}
