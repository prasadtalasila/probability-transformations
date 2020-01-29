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
#include "pt/table/table.cpp"
#include "pt/generators/std/uniform.cpp"

class range_experiment {
  public:
    range_experiment(unsigned int threads,
      unsigned long long int Nblocks, unsigned int Nincrements);
    void binomial_dist();
    void const_dist(); //pass parameters of each distribution as arguments
    void geom_dist();
    void increment_dist();
    void poisson_dist();
    void run_all();
    void uniform_dist();
  private:
    void binomial_dist(unsigned int N, std::string s);
    void geom_dist(double p, std::string s);
    void poisson_dist(unsigned int lambda, std::string s);
    unsigned int run();
    void time_experiment(std::string dist_name);
    void uniform_dist(unsigned long int max, std::string s);

    unsigned int threads;
    unsigned long long int Nblocks;
    unsigned int Nincrement;
    unsigned long long int max_steps; //initialize in constructor
    pt::experiments::range_experiment *range_experiment_ptr;
  };
