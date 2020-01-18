#include <chrono>
#include <cmath>
#include <functional>
#include <iostream>
#include <list>

#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/const.cpp"
#include "pt/generators/std/geom.cpp"
#include "pt/generators/std/increment.cpp"
#include "pt/generators/std/poisson.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/uniform.cpp"

class range_experiment_benchmark {
  public:
    range_experiment_benchmark(unsigned int threads,
      unsigned long long int Nblocks, unsigned int Nincrements);
    ~range_experiment_benchmark();
    void binomial_dist();
    void const_dist(); //pass parameters of each distribution as arguments
    void geom_dist();
    void increment_dist();
    void log_dist();
    void poisson_dist();
    void run_all();
    void uniform_dist();
  private:
    unsigned int run();
    void time_experiment(std::string dist_name);

    unsigned int threads;
    unsigned long long int Nblocks;
    unsigned int Nincrement;
    unsigned long long int max_steps; //initialize in constructor
    pt::experiments::range_experiment *range_experiment_ptr;
  };

range_experiment_benchmark::range_experiment_benchmark(
  unsigned int threads, unsigned long long int Nblocks,
  unsigned int Nincrement) : threads(threads), Nblocks(Nblocks),
  Nincrement(Nincrement) {
  max_steps = Nblocks / (threads*Nincrement);
}

range_experiment_benchmark::~range_experiment_benchmark() {
  delete range_experiment_ptr;
}

void range_experiment_benchmark::binomial_dist() {
    std::list<pt::generators::std::BinomialDist> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::BinomialDist(i,
        std::pow(10,5), 0.5));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("binomial_dist");
}

void range_experiment_benchmark::const_dist() {
    std::list<pt::generators::std::const_distribution> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::const_distribution(1));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("const_dist");
}

void range_experiment_benchmark::geom_dist() {
    std::list<pt::generators::std::GeometricDist> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::GeometricDist(i, 0.05));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("geom_dist");
}

void range_experiment_benchmark::increment_dist() {
    std::list<pt::generators::std::increment_distribution> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::increment_distribution(i));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("increment_dist");
}

void range_experiment_benchmark::poisson_dist() {
    std::list<pt::generators::std::PoissonDist> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::PoissonDist(i, 1));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("poisson_dist");
}

void range_experiment_benchmark::uniform_dist() {
    std::list<pt::generators::std::UniformDist> dist_list ;
    for (unsigned int i = 1; i <= threads; i++) {
      dist_list.push_back(pt::generators::std::UniformDist(
        //i, 0, 10));
        i, 0, 9*(std::pow(10,5))));
    }
    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());

    range_experiment_ptr = new pt::experiments::range_experiment {gen};
    time_experiment("uniform_dist");
}

void range_experiment_benchmark::run_all() {
  binomial_dist();
  const_dist();
  geom_dist();
  increment_dist();
  poisson_dist();
  uniform_dist();
}

unsigned int range_experiment_benchmark::run() {
    pt::dedup::Table merged_table;
    /*
    //detailed log of a range experiment in progress
    std::cout << "threads,Nincrement,blocks,"
      "table_size,time_taken(us)" << std::endl;
    std::cout << "max_step=" << max_steps << std::endl;
    */
    for (unsigned long long int steps = 1; steps <= max_steps; steps++) {
      range_experiment_ptr->run(Nincrement);
      std::tie(merged_table, std::ignore) = range_experiment_ptr->
        merge_tables(merged_table);
      /*
      auto start = std::chrono::high_resolution_clock::now();
      range_experiment_ptr->run(Nincrement);
      std::tie(merged_table, std::ignore) = range_experiment_ptr->
        merge_tables(merged_table);
      auto end = std::chrono::high_resolution_clock::now();
      auto time_taken = std::chrono::duration_cast<
        std::chrono::microseconds>(end - start);
      std::cout << threads << "," << Nincrement << ","
        << threads*steps*Nincrement
        << "," << merged_table.entries() << "," << time_taken.count()
        << std::endl;
      */
    }
    return merged_table.entries();
  }


void range_experiment_benchmark::time_experiment(std::string dist_name) {
  auto start = std::chrono::high_resolution_clock::now();
  auto table_size = run();
  auto end = std::chrono::high_resolution_clock::now();
  auto time_taken = std::chrono::duration_cast<
    std::chrono::seconds>(end - start);

  std::cout << dist_name << "," << threads << "," << Nincrement << ","
    << Nblocks << "," << table_size << "," << time_taken.count() << std::endl;
  }

int main() {
  std::cout << "Run-1:" << std::endl;
  std::cout << "------" << std::endl;
  std::cout << "dist_name,threads,Nincrement,Nblocks,table_size,\
time_taken(sec)" << std::endl;

  unsigned int threads = 1;
  unsigned long long int Nblocks = std::pow(10,5);
  unsigned int Nincrement = std::pow(10,3);
  range_experiment_benchmark benchmark(threads, Nblocks, Nincrement);
  benchmark.run_all();
  std::cout << std::endl << std::endl;

  std::cout << "Run-2:" << std::endl;
  std::cout << "------" << std::endl;
  std::cout << "dist_name,threads,Nincrement,Nblocks,table_size,\
time_taken(sec)" << std::endl;

  threads = 10;
  Nblocks = std::pow(10,5);
  Nincrement = std::pow(10,3);
  range_experiment_benchmark benchmark10 {threads, Nblocks, Nincrement};
  benchmark10.run_all();

}
