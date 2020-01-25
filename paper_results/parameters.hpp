#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <list>
#include <tuple>
#include <vector>

#include "pt/generators/std/log.cpp"

/*
This file contains the relevant parameters of all the probability
distributions. In order to generate different results,
all you have to do is change the respective distribution
parameters here and then build the project.
*/

namespace paper_results {
  std::vector<std::pair<unsigned int, float>> binomial_parameters();
  std::vector<float> geom_parameters();
  std::vector<unsigned int> poisson_parameters();
  std::vector<unsigned int> uniform_parameters();
  std::vector<unsigned long long int> Nblocks_vector();

  // next two parameters must be powers of 10
  unsigned long long int Nblocks_limit = std::pow(10,8);
  unsigned long long int max_Nincrement = std::pow(10,4);
  unsigned int threads = 10;
}


std::vector<std::pair<unsigned int, float>>
  paper_results::binomial_parameters() {
  std::vector<std::pair<unsigned int, float>> binomial_params;
  for (float prob = 0.1; prob < 1; prob += 0.1) {
    binomial_params.push_back(
      std::pair<unsigned int, float>(std::pow(10,6),prob));
  }
  for (auto scale = 5; scale >= 1; scale = scale - 1) {
    for (unsigned int N = std::pow(10, scale); N < std::pow(10, scale+1);
           N += std::pow(10, scale)) {
        for (float prob = 0.1; prob < 1; prob += 0.1) {
          binomial_params.push_back(std::pair<unsigned int, float>(N,prob));
        }
    }
  }
  std::reverse(binomial_params.begin(), binomial_params.end());
  return binomial_params;
  }

std::vector<float> paper_results::geom_parameters() {
  std::vector<float> pv;
  for (auto scale = 5; scale > 0; scale--) {
    for (auto prob = std::pow(10, -scale); prob < std::pow(10, 1-scale);
      prob += std::pow(10, -scale)) {
      pv.push_back(prob);
    }
  }
  std::reverse(pv.begin(), pv.end());
  return pv;
}

std::vector<unsigned int> paper_results::poisson_parameters() {
  std::vector<unsigned int> pv;
  for (unsigned int lambda = 1; lambda <= 10; lambda++) {
    pv.push_back(lambda);
  }
  return pv;
}

std::vector<unsigned int> paper_results::uniform_parameters() {
  std::vector<unsigned int> Maxv;
  Maxv.push_back(std::pow(10,6));
  for (auto scale = 5; scale >= 1; scale = scale - 1) {
    for (unsigned int max = std::pow(10, scale); max < std::pow(10, scale+1);
      max += std::pow(10, scale)) {
      Maxv.push_back(max);
    }
  }
  std::reverse(Maxv.begin(), Maxv.end());
  return Maxv;
}

std::vector<unsigned long long int> paper_results::Nblocks_vector() {
  pt::generators::std::log_distribution log {10};
  std::vector<unsigned long long int> Nblocks_vec;
  unsigned long long int number;

  do {
    number = log();
    Nblocks_vec.push_back(number);
  } while (number < Nblocks_limit);
  return Nblocks_vec;
}
