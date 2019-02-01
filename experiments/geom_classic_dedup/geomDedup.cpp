/*
Deduplication of input following the geometric distribution.
*/

#include <math.h>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

void multiple_experiments();
unsigned int geometric_classic_dedup(unsigned int seed, float prob, unsigned int Nblocks);
int digits(unsigned int number);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  aloha::aloha dataLog {std::string("./geom_classic_dedup.log")};
  dataLog.data("seed,probability,N,Sdt,CGd");

  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Sdt = size of deduplication table (a positive integer)
  f = number of files
  CGd = compression gain of the classic deduplication
  */
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int Sdt;
  int f=1;
  float CGd;

  /*
  Iterate over different input sizes (Nblocks) and different probabilities (prob)
  of geometric distribution and different random seeds.
  */
  std::random_device rd;
  int increment = 1;
  char str [100];
  for (auto Nblocks = 10000; Nblocks <= 1000000; Nblocks += increment) {
    for (auto prob = 0.001; prob < 0.015; prob += 0.05) {
      for (auto trial = 0; trial < 50; trial++) {
        auto seed = rd();
        Sdt = geometric_classic_dedup(seed, prob, Nblocks);
        CGd = pt::dedup::compression_gain(m, Smd, Nblocks, Si, Sdt, f);
        snprintf(str, 100, "%u,%f,%u,%u,%f", seed, prob, Nblocks, Sdt, CGd);
        dataLog.data(str);
      }
    }
    increment = pow(10, digits(Nblocks)-1);
  }
}

unsigned int geometric_classic_dedup(unsigned int seed, float prob, unsigned int Nblocks) {
  pt::generators::std::GeometricDist gen {seed, prob};
  pt::dedup::Table dedupTable;

  //one cold run of the random number generator
  gen(100000);

  auto i = Nblocks;
  while (i-- > 0)
    dedupTable.insert(gen());

  return dedupTable.entries();
}

int digits(unsigned int number) {
  int digits = 0;
  while(number > 0) {
    number = number/10;
    digits++;
  }
  return digits;
}
