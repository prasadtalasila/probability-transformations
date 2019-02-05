/*
Deduplication of input following the geometric distribution.
*/

#include <math.h>
#include <random>
#include <aloha/aloha.hpp>

#include "util.hpp"
#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

void multiple_experiments();
unsigned int geometric_classic_dedup(unsigned int seed, float prob,
                                     unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  aloha::aloha dataLog {std::string("./geom_classic_dedup.log")};
  dataLog.data("seed,probability,N,Sdt,CGd");
  dataLog.timestamp_on();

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
  N = 1,2,..,9,10,20,...,90,100,200,300,...,900,1000,2000,....,10^12
  prob = 10^⁻5,2x10^-5,...,9x10^-5,10^-4,2x10^-4,...,9x10^-4,10^-3,....,
         10^⁻1,2x10^-1,...,9x10^-1
  */
  std::random_device rd;
  int increment = 1;
  char str [100];
  for (unsigned long long Nblocks = pow(10,12); Nblocks <= pow(10,12); Nblocks += increment) {
    for (auto scale = 5; scale > 0; scale--) {
      for (auto prob = pow(10, -scale); prob < pow(10, 1-scale);
           prob += pow(10, -scale)) {
          for (auto trial = 0; trial < 50; trial++) {
            auto seed = rd();
            Sdt = geometric_classic_dedup(seed, prob, Nblocks);
            CGd = pt::dedup::compression_gain(m, Smd, Nblocks, Si, Sdt, f);
            snprintf(str, 100, "%u,%f,%llu,%u,%f", seed, prob, Nblocks, Sdt, CGd);
            dataLog.data(str);
          }
      }
    }
    increment = pow(10, digits(Nblocks)-1);
  }
}

unsigned int geometric_classic_dedup(unsigned int seed, float prob,
                                     unsigned long long Nblocks) {
  //create header for the data log
  aloha::aloha progressLog {std::string("./geom_classic_dedup_progress.log")};
  char str [100];
  snprintf(str, 100, "seed, probability, Nbloks, progress");
  progressLog.info(str);

  pt::generators::std::GeometricDist gen {seed, prob};
  pt::dedup::Table dedupTable;

  //one cold run of the random number generator
  gen(100000);

  auto i = Nblocks;
  while (i-- > 0) {
    snprintf(str, 100, "%u,%f,%llu,%llu", seed, prob, Nblocks, i);
    progressLog.info(str);
    dedupTable.insert(gen());
  }

  return dedupTable.entries();
}
