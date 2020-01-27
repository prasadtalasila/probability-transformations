#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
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

  unsigned int trials = 5;
  // next two parameters must be powers of 10
  unsigned long long int Nblocks_limit = std::pow(10,2);
  unsigned long long int max_Nincrement = std::pow(10,4);

  // increase to a larger number only on servers with
  //more than twenty virtual processors
  unsigned int threads = 10;
  unsigned int max_pdf_entries = 500;

  //distribution-specific limits
  unsigned long long int binomial_maxN = std::pow(10,2);
  float geom_minP = std::pow(10,-2);
  unsigned int max_lambda = std::pow(10,2);
  //min(Nblocks_limit, max_limit) given below will be taken as
  //the max_limit
  unsigned int max_limit = std::pow(10,3);

  //experiment parameters
  /*
  Common parameters
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Nblocks = number of blocks per file
  f = number of files
  Sdt = size of deduplication table (a positive integer)
  CGd = compression gain of the classic deduplication

  //parameters specific to generalized deduplication
  Spi = size of pivot index (a positive integer)
  Sp =  size of pivot (a positive integer)
  Sd =  size of deviation (a positive integer)
  */
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int f=1;

  int Spi = 2;
  int Sp = 1022;
  int Sd = 1;
}

std::vector<std::pair<unsigned int, float>>
  paper_results::binomial_parameters() {
  auto Nblocks_vec = paper_results::Nblocks_vector();
  std::vector<std::pair<unsigned int, float>> binomial_params;

  for (auto Nblocks : Nblocks_vec) {
    if (Nblocks > binomial_maxN)
      break;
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
      if (prob >= geom_minP)
        pv.push_back(prob);
    }
  }
  std::reverse(pv.begin(), pv.end());
  return pv;
}

std::vector<unsigned int> paper_results::poisson_parameters() {
  std::vector<unsigned int> pv;
  for (unsigned int lambda = 1; lambda <= max_lambda; lambda++) {
    pv.push_back(lambda);
  }
  return pv;
}

std::vector<unsigned int> paper_results::uniform_parameters() {
  auto Nblocks_vec = Nblocks_vector();
  std::vector<unsigned int> Maxv, Maxv_temp;

  for (auto max : Nblocks_vector()) {
    if (max <= max_limit) {
      Maxv.push_back(max);
    }
  }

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
