#include <algorithm>
#include <tuple>

#include "parameters.hpp"
#include "pt/generators/std/distribution.hpp"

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
  pt::generators::std::log_dist log {10};
  std::vector<unsigned long long int> Nblocks_vec;
  unsigned long long int number;

  do {
    number = log();
    Nblocks_vec.push_back(number);
  } while (number < Nblocks_limit);
  return Nblocks_vec;
}
