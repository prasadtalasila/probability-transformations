/*
Deduplication of input following the geometric distribution.
*/

#include <random>

#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

int main() {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table dedupTable;

  return 0;
}
