#include "collector.hpp"

std::vector<std::string> collector::str_vec =
  std::vector<std::string> {};

void collector::store(std::string str) {
  str_vec.push_back(str);
}

std::vector<std::string> collector::get() {
  return str_vec;
}

void collector::clear() {
  str_vec.clear();
}
