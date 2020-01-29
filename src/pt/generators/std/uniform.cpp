/*
integer generator from uniform distribution.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::uniform_dist::uniform_dist(unsigned int seed,
    unsigned int min, unsigned int max) :
    seed(seed), min(min), max(max), gen(seed), uniform(min, max) { }

pt::generators::std::uniform_dist::~uniform_dist() { }

void pt::generators::std::uniform_dist::reset() {
    gen = ::std::mt19937_64(seed);
    uniform = ::std::uniform_int_distribution<>(min, max);
}

bool pt::generators::std::uniform_dist::operator==(
  pt::generators::std::uniform_dist &other) {
    return ::std::tie(seed, min, max) ==
           ::std::tie(other.seed, other.min, other.max);
}

unsigned int pt::generators::std::uniform_dist::operator()() {
    return uniform(gen);
}

unsigned int pt::generators::std::uniform_dist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      uniform(gen);
    return uniform(gen);
}
