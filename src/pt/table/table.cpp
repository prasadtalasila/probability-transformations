#include "table.hpp"

namespace pt {
table::table(pt::storage_if& storage) : m_storage(storage) { }

void table::begin() { }

bool table::has_next() {
  return true;
}

std::string table::next() {
  return std::string {};
}

std::vector<float> table::pdf() {
  return std::vector<float> {};
}

std::vector<float> table::original_pdf() {
  return std::vector<float> {};
}

std::vector<double> table::frequencies() {
  return std::vector<double> {};
}

bool table::get([[maybe_unused]] std::string hash_string, [[maybe_unused]] double& frequency) {
  return true;
}

bool table::get([[maybe_unused]] std::string hash_string, [[maybe_unused]] std::vector<uint8_t>& chunk) {
  return true;
}

std::vector<std::string> table::keys() {
  return std::vector<std::string> {};
}

std::pair<bool, std::string> table::put([[maybe_unused]] std::vector<uint8_t>& chunk) {
  return std::pair<bool, std::string> {};
}

bool table::remove([[maybe_unused]] std::string hash_string) {
  return true;
}

double table::size() {
  return 0;
}

}

