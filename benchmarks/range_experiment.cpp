#include <iostream>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/generators/std/const.cpp"


int main() {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist1 {1};
  pt::generators::std::const_distribution const_dist2 {2};
  pt::generators::std::const_distribution const_dist3 {3};
  pt::generators::std::const_distribution const_dist4 {4};
  pt::generators::std::const_distribution const_dist5 {5};
  gen.push_back(const_dist1);
  gen.push_back(const_dist2);
  gen.push_back(const_dist3);
  gen.push_back(const_dist4);
  gen.push_back(const_dist5);

  pt::experiments::range_experiment range_experiment {gen};

  auto deduptables = range_experiment.run(300);
  int table_size = deduptables.size();
  assert(table_size == 5 &&
    "Only one table should have been produced by range_experiment");

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    assert((unsigned int) itr->entries() == (unsigned int) 1 &&
      "Only one entry should have been in the solo table.");
    itr++;
  }

  auto itr2 = deduptables.begin();
  while (itr2 != deduptables.end()) {
    auto freq_vector = itr2->frequencies();
    auto freq_actual = *(freq_vector.begin());
    assert(freq_actual == 300 &&
      "The table elemnt should have been repeated 300 times.");
    itr2++;
  }
}
