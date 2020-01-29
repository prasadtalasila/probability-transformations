/*
constant generator produces same number given in constructor
any number of times.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::const_dist::const_dist(unsigned int seed)
 : seed(seed) { }

pt::generators::std::const_dist::~const_dist() { }

void pt::generators::std::const_dist::reset() { }

bool pt::generators::std::const_dist::operator==(
  pt::generators::std::const_dist &other) {
    return seed == other.seed;
}

unsigned int pt::generators::std::const_dist::operator()() {
    return seed;
}

unsigned int pt::generators::std::const_dist::operator()(
  [[maybe_unused]] unsigned int steps) {
  return seed;
}
