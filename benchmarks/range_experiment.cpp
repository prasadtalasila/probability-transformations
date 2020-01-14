#include <cmath>
#include <iostream>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/generators/std/const.cpp"

class range_experiment_benchmark {
  public:
    void const_dist(unsigned int threads, unsigned long long int Nblocks,
      unsigned int Nincrements);
    void increment_dist(unsigned int threads, unsigned long long int Nblocks,
      unsigned int Nincrement);
};

void range_experiment_benchmark::const_dist(
  [[maybe_unused]] unsigned int threads,
  unsigned long long int Nblocks,
  unsigned int Nincrement) {
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
    pt::generators::std::const_distribution const_dist { 1 };
    pt::dedup::Table base_table;

    for (unsigned int i = 1; i <= threads; i++) {
      const_dist = pt::generators::std::const_distribution { i };
      gen.push_back(const_dist);
    }
    pt::experiments::range_experiment range_experiment {gen};
    unsigned long long int blocks, max_steps;
    max_steps = Nblocks / (threads*Nincrement);
    for (unsigned long long int steps = 1; steps <= max_steps; steps++) {
      blocks = steps*threads*Nincrement;
      range_experiment.run(blocks);
      range_experiment.run(blocks);
      std::tie(base_table, std::ignore) = range_experiment.
        merge_tables(base_table);
      range_experiment.set_tables(base_table);
    }
    std::cout << "table size = " << base_table.entries() << std::endl;
}



int main() {
  range_experiment_benchmark benchmark;
  //benchmark.const_dist(1, 1000, 100);
  //benchmark.const_dist(10, std::pow(10,5), 100);
  //benchmark.const_dist(10, std::pow(10,8), 100);
}
