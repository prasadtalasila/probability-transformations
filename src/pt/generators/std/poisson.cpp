/*
integer generator from poisson distribution.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::poisson_dist::poisson_dist(unsigned int seed,
    unsigned int lambda) : seed(seed), lambda(lambda), gen(seed),
    poisson(lambda) { }

pt::generators::std::poisson_dist::~poisson_dist() { }

void pt::generators::std::poisson_dist::reset() {
    gen = ::std::mt19937_64(seed);
    poisson = ::std::poisson_distribution<>((double) lambda);
}

bool pt::generators::std::poisson_dist::operator==(
  pt::generators::std::poisson_dist &other) {
    return ::std::tie(seed, lambda) ==
           ::std::tie(other.seed, other.lambda);
}

unsigned int pt::generators::std::poisson_dist::operator()() {
    return poisson(gen);
}

unsigned int pt::generators::std::poisson_dist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      poisson(gen);
    return poisson(gen);
}
