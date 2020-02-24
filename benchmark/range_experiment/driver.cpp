#include "range_experiment.hpp"

#include <iostream>

int main() {
  std::cout << "Run-1:" << std::endl;
  std::cout << "------" << std::endl;
  std::cout << "dist_name,dist_parameters,threads,Nincrement,Nblocks,\
table_size,time_taken(sec)" << std::endl;

  unsigned int threads = 10;
  unsigned long long int Nblocks = std::pow(10,5);
  unsigned int Nincrement = std::pow(10,4);
  range_experiment benchmark10 {threads, Nblocks, Nincrement};
  benchmark10.run_all();
  std::cout << std::endl << std::endl;

  std::cout << "Run-2:" << std::endl;
  std::cout << "------" << std::endl;
  std::cout << "dist_name,dist_parameters,threads,Nincrement,Nblocks,\
table_size,time_taken(sec)" << std::endl;

  threads = 1;
  Nblocks = std::pow(10,5);
  Nincrement = std::pow(10,4);
  range_experiment benchmark {threads, Nblocks, Nincrement};
  benchmark.run_all();
}
