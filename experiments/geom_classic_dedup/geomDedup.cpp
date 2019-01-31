/*
Deduplication of input following the geometric distribution.
*/

#include <random>
#include <aloha/aloha.hpp>

#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

int main() {
  aloha::aloha log;
  aloha::aloha dataLog {std::string("./geoDedup.log")};
  log.timestamp_on();
  dataLog.timestamp_on();

  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table dedupTable;
  log.success("Deduplication on Geometric Distribution experiment complete");
  dataLog.data("one");

  return 0;
}
