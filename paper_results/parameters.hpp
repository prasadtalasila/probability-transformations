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
  std::vector<unsigned long long int> uniform_parameters();
  std::vector<unsigned long long int> Nblocks_vector();

  // next two parameters must be powers of 10
  unsigned long long int Nblocks_limit = std::pow(10,2);
  unsigned long long int max_Nincrement = std::pow(10,4);
  unsigned int threads = 10;
  unsigned int max_pdf_entries = 300;

  //experiment parameters
  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Sdt = size of deduplication table (a positive integer)
  f = number of files
  CGd = compression gain of the classic deduplication
  prob = probability of binomial distribution
  */
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int f=1;
}


std::vector<std::pair<unsigned int, float>>
  paper_results::binomial_parameters() {
  auto Nblocks_vec = paper_results::Nblocks_vector();
  std::vector<std::pair<unsigned int, float>> binomial_params;

  for (auto Nblocks : Nblocks_vec) {
    for (float prob = 0.1; prob < 1; prob += 0.1) {
      binomial_params.push_back(
        std::pair<unsigned int, float>(Nblocks,prob));
    }
  }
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

std::vector<unsigned long long int> paper_results::uniform_parameters() {
  return Nblocks_vector();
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
