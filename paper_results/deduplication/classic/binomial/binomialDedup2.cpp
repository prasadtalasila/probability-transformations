/*
This experiment uses the pt::experiments::single_experiment class to perform
incremental experiments.
*/
#include <cmath>
#include <iostream>
#include <random>

#include <aloha/aloha.hpp>

#include "pt/dedup/table.cpp"
#include "pt/experiments/single_experiment.cpp"
#include "pt/generators/std/binomial.cpp"

int main() {
  pt::dedup::Table deduptable;
  int increment = 1;
  std::random_device rd;
  unsigned long long int Nblocks;
  pt::experiments::single_experiment* experiment_ptr;
  for (Nblocks = 1; Nblocks < pow(10,8); Nblocks += increment) {
    for (auto scale = 5; scale >= 1; scale = scale - 1) {
      for (unsigned int N = std::pow(10, scale); N < std::pow(10, scale+1);
        N += std::pow(10, scale)) {
        for (float prob = 0.1; prob < 1.0; prob += 0.1) {
          for (auto trial = 0; trial < 5; trial++) {
            auto seed = rd();
            auto binomial = pt::generators::std::BinomialDist {seed, N, prob};

            experiment_ptr = new pt::experiments::single_experiment {binomial, deduptable};
            deduptable = experiment_ptr->run(increment);
            delete experiment_ptr;

            std::cout << seed << "," << N << "," << prob << "," << Nblocks
              << "," << deduptable.entries() << std::endl;
          }
        }
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }

  return 0;
}
