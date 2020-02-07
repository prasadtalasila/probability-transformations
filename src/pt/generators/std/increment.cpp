/*
increment generator produces an arithmetic sequence
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::increment_dist::increment_dist(
  unsigned int seed, unsigned int increment)
 : seed(seed), increment(increment), current_value(seed) { }

pt::generators::std::increment_dist::~increment_dist() { }

void pt::generators::std::increment_dist::reset() {
  current_value = seed;
}

bool pt::generators::std::increment_dist::operator==(
  pt::generators::std::increment_dist &other) {
    return ::std::tie(seed, increment) ==
           ::std::tie(other.seed, other.increment);
}

unsigned int pt::generators::std::increment_dist::operator()() {
  current_value = current_value + increment;
  return current_value;
}

unsigned int pt::generators::std::increment_dist::operator()(
  unsigned int steps) {
  current_value = current_value + steps*increment;
  return current_value;
}
