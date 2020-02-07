/*
log generator produces a logarithmic sequence
with a base value.
*/
#include <cassert>
#include <cmath>
#include <tuple>

#include "pt/generators/std/distribution.hpp"

pt::generators::std::log_dist::log_dist(unsigned int base)
 : base(base) {
   assert(base > 0 &&
     "Invalid base value for log generator");
 }

pt::generators::std::log_dist::~log_dist() { }

void pt::generators::std::log_dist::reset() {
  power = 0;
  multiplier = 1;
}

bool pt::generators::std::log_dist::operator==(
  pt::generators::std::log_dist &other) {
    return base == other.base;
}

unsigned int pt::generators::std::log_dist::operator()() {
  auto value = multiplier*(::std::pow(base,power));
  multiplier++;
  if (multiplier % base == 0) {
    multiplier = 1;
    power++;
  }
  return value;
}

unsigned int pt::generators::std::log_dist::operator()(
  unsigned int steps) {
  auto i = steps;
  while (i-- > 1)
    (*this)();
  return (*this)();
}
