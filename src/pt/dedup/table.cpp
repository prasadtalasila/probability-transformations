#include <algorithm>
#include <iostream>

#include "dedup.hpp"
#include "util.hpp"

pt::dedup::Table::Table() {

}
void pt::dedup::Table::clear() {
  deduptable.clear();
}
unsigned int pt::dedup::Table::entries() {
  return deduptable.size();
}

std::vector<float> pt::dedup::Table::pdf() {
  std::vector<float> pdf_vector;
  auto freq_vector = pt::dedup::Table::frequencies();
  unsigned int total_blocks = 0;

  for (auto i : freq_vector)
    total_blocks += i;

  for (auto i : freq_vector) {
    auto pdf_i = truncate_n_digits((float) i/total_blocks, 3);
    pdf_vector.push_back(pdf_i);
  }

  return pdf_vector;
}

std::vector<float> pt::dedup::Table::originalPdf() {
  std::map<unsigned int, unsigned int> newtable(deduptable);
  int frequency = 0;
  unsigned int total_blocks = 0;
  std::vector<float> freq_vector, pdf_vector;

  //insert empty values at the beginning to generate proper pdf
  unsigned int highest = 0;
  if(newtable.empty())
    return pdf_vector;

  highest = newtable.rbegin()->first;
  for(unsigned int index = 1; index < highest; index++) {
    auto search = newtable.find(index);
    if (search == newtable.end())
      newtable.insert(std::pair<unsigned int,unsigned int>(index, frequency));
  }

  for(std::map<unsigned int, unsigned int>::iterator itr = newtable.begin();
      itr != newtable.end(); ++itr) {
    freq_vector.push_back(itr->second);
    total_blocks += itr->second;
  }

  for (auto i : freq_vector) {
    auto pdf_i = truncate_n_digits((float) i/total_blocks, 3);
    pdf_vector.push_back(pdf_i);
  }

  return pdf_vector;
}

std::vector<unsigned int> pt::dedup::Table::frequencies() {
  std::vector<unsigned int> freq_vector;
  for(std::map<unsigned int, unsigned int>::iterator itr = deduptable.begin();
    itr != deduptable.end(); ++itr) {
    freq_vector.push_back(itr->second);
  }
  std::sort(freq_vector.begin(), freq_vector.end());
  std::reverse(freq_vector.begin(), freq_vector.end());

  return freq_vector;
}

bool pt::dedup::Table::insert(unsigned int block) {
  //compute index later using a hash function
  auto index = block;
  bool status;
  unsigned int frequency = 1;
  auto search = deduptable.find(index);
  if (search == deduptable.end()) {
    deduptable.insert(std::pair<unsigned int,unsigned int>(index, frequency));
    status = true;
  } else {
    frequency = search -> second;
    search -> second = ++frequency;
    status = false;
  }
  return status;
}
