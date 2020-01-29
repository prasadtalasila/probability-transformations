/*
integer generator from geometric distribution.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::geometric_dist::geometric_dist(unsigned int seed, float prob) :
    seed(seed), prob(prob), gen(seed), gd(prob) { }

pt::generators::std::geometric_dist::~geometric_dist() { }

void pt::generators::std::geometric_dist::reset() {
    gen = ::std::mt19937_64(seed);
    gd = ::std::geometric_distribution<>(prob);
}

bool pt::generators::std::geometric_dist::operator==(
  pt::generators::std::geometric_dist &other) {
    return ::std::tie(seed, prob) ==
           ::std::tie(other.seed, other.prob);
}

unsigned int pt::generators::std::geometric_dist::operator()() {
    return gd(gen);
}

unsigned int pt::generators::std::geometric_dist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      gd(gen);
    return gd(gen);
}
