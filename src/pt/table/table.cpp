#include "pt/util.hpp"
#include "table.hpp"

#include <algorithm>

namespace {

std::vector<double> fetch_frequencies(pt::storage_if& storage) {
  auto keys = storage.keys();
  std::vector<double> freq_vec;
  double frequency = 0;

  for (auto key : keys) {
    frequency = 0;
    storage.get(key, frequency);
    freq_vec.push_back(frequency);
  }
  return freq_vec;
}

std::vector<float> create_pdf(pt::storage_if& storage, bool sort) {
  auto freq_vec = fetch_frequencies(storage);

  if(sort) {
  std::sort(freq_vec.begin(), freq_vec.end());
  std::reverse(freq_vec.begin(), freq_vec.end());
  }

  double total_blocks = 0;
  for (auto freq : freq_vec) {
    total_blocks += freq;
  }

  std::vector<float> pdf_vec;
  for (auto freq : freq_vec) {
  auto pdf_i = pt::truncate_n_digits(
    static_cast<float>(freq)/static_cast<float>(total_blocks), 3);
  pdf_vec.push_back(pdf_i);
  }
  return pdf_vec;
}

}
namespace pt {
table::table(pt::storage_if& storage, pt::config config_arg) : 
  m_storage(storage) {
  auto pdf_config = config_arg.get<double>("max_pdf_entries");
  if (pdf_config.first) {
    m_max_pdf_entries = pdf_config.second;
  } else {
    throw "invalid config provided to constructor of table class.";
  }
}

bool table::get(std::string hash_string, double& frequency) {
  return m_storage.get(hash_string, frequency);
}

bool table::get(std::string hash_string, std::vector<uint8_t>& data) {
  return m_storage.get(hash_string, data);
}

std::vector<std::string> table::keys() {
  return m_storage.keys();
}

std::pair<bool, std::string> table::put(std::vector<uint8_t>& data, double count) {
  return m_storage.put(data, count);
}

bool table::put(std::string hash_string, double count) {
  return m_storage.put(hash_string, count);
}

bool table::remove(std::string hash_string, double count) {
  return m_storage.remove(hash_string, count);
}

double table::size() {
  return m_storage.size();
}

bool table::blocks_stored() {
  return m_storage.blocks_stored();
}

void table::begin() { 
  m_storage.begin();
 }

bool table::has_next() {
  return m_storage.has_next();
}

std::string table::next() {
  return m_storage.next();
}

std::vector<float> table::pdf() {
  return create_pdf(m_storage, true);
}

std::vector<float> table::original_pdf() {
  return create_pdf(m_storage, false);
}

std::vector<double> table::frequencies() {
  auto freq_vec = fetch_frequencies(m_storage);
  std::sort(freq_vec.begin(), freq_vec.end());
  std::reverse(freq_vec.begin(), freq_vec.end());

  return freq_vec;
}

}

