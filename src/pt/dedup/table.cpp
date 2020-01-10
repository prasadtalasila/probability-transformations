#include <algorithm>
#include <iostream>
#include <utility>

#include "dedup.hpp"
#include "util.hpp"

pt::dedup::Table::Table() { }

void pt::dedup::Table::clear() {
  deduptable.clear();
}
unsigned int pt::dedup::Table::entries() const {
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
  auto index = hash(block);
  bool status;
  unsigned int frequency = 1;
  auto search = deduptable.find(index);
  if (search == deduptable.end()) {
    status = insert(block, frequency);
  } else {
    frequency = search -> second;
    search -> second = ++frequency;
    status = false;
  }
  return status;
}

bool pt::dedup::Table::insert(unsigned int block, unsigned int frequency) {
  //compute index later using a hash function
  auto index = hash(block);
  bool status = false;
  std::tie(std::ignore, status) =
    deduptable.insert(std::pair<unsigned int,unsigned int>(index, frequency));
  return status;
}

std::map<unsigned int, unsigned int>::iterator
 pt::dedup::Table::find(unsigned int block) {
  return deduptable.find(block);
}

std::map<unsigned int, unsigned int>::const_iterator pt::dedup::Table::begin() const {
  return deduptable.begin();
}

std::map<unsigned int, unsigned int>::const_iterator pt::dedup::Table::end() const {
  return deduptable.end();
}

void pt::dedup::Table::merge(pt::dedup::Table otable) {
  auto itr = otable.begin();
  while (itr != otable.end()) {
    auto base_itr = deduptable.find(itr->first);
    if (base_itr != deduptable.end())
      base_itr->second = base_itr->second + itr->second;
    else
      insert(itr->first, itr->second);
    itr++;
  }
}

bool pt::dedup::Table::demerge(pt::dedup::Table otable) {
  int base_freq, ofreq;
  auto itr = otable.begin();
  while (itr != otable.end()) {
    auto base_itr = deduptable.find(itr->first);
    base_freq = (int) base_itr->second;
    ofreq = (int) itr->second;
    if (base_itr != deduptable.end() && base_freq - ofreq >= 0)
      base_itr->second = base_itr->second - itr->second;
    else
      throw std::invalid_argument(
        "demerge target table frequencies greater than those of base table");
    itr++;
  }
  return true;
}


unsigned int pt::dedup::Table::hash(unsigned int block) {
  //compute index later using a hash function
  return block;
}

//Ref: https://stackoverflow.com/questions/8473009/how-to-efficiently-compare-two-maps-of-strings-in-c-only-for-a-subset-of-the-k
bool pt::dedup::Table::operator==(Table const other) {
  // No predicate needed because there is operator== for pairs already.
  return entries() == other.entries()
      && std::equal(begin(), end(),
                    other.begin());
}

bool compare_tables(std::vector<pt::dedup::Table>& lhs,
  std::vector<pt::dedup::Table>& rhs) {
  if (lhs.size() != rhs.size())
    return false;

  auto status = true;
  auto itr_l = lhs.begin();
  auto itr_r = rhs.begin();
  while (itr_l != lhs.end() && itr_r != rhs.end()) {
    if (*itr_l == *itr_r)
        ;
    else
      status = false;
    itr_l++; itr_r++;
  }
  return status;
}
