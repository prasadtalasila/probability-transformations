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
unsigned int geometric_GR_dedup(unsigned int seed, float prob,
                                unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  aloha::aloha dataLog {std::string("./geom_GR_Dedup.log")};
  dataLog.data("seed,probability,N,Sgdt,CGgd");
  dataLog.timestamp_on();

  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  N = number of blocks per file
  Spi = size of pivot index (a positive integer)
  Sp =  size of pivot (a positive integer)
  Sd =  size of deviation (a positive integer)
  Sgdt = size of generalized deduplication table (a positive integer)
  f = number of files
  CGgd = compression gain of the generalized deduplication
  */
  int m = 1024;
  int Smd = 40;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 2;
  int Sgdt;
  int f=1;
  float CGgd;

  /*
  Iterate over different input sizes (Nblocks) and different probabilities (prob)
  of geometric distribution and different random seeds.
  */
  std::random_device rd;
  int increment = 1;
  char str [100];
  for (unsigned long long Nblocks = 1; Nblocks <= pow(10,12); Nblocks += increment) {
    for (auto scale = 5; scale > 0; scale--) {
      for (auto prob = pow(10, -scale); prob < pow(10, 1-scale);
           prob += pow(10, -scale)) {
          for (auto trial = 0; trial < 50; trial++) {
            auto seed = rd();
            Sgdt = geometric_GR_dedup(seed, prob, Nblocks);
            CGgd = pt::dedup::compression_gain_gd(m, Smd, Nblocks,
                                                  Spi, Sp, Sd, Sgdt, f);
            snprintf(str, 100, "%u,%f,%llu,%u,%f", seed, prob, Nblocks, Sgdt, CGgd);
            dataLog.data(str);
          }
      }
    }
    increment = pow(10, digits(Nblocks)-1);
  }
}

unsigned int geometric_GR_dedup(unsigned int seed, float prob,
                                unsigned long long Nblocks) {
  //create header for the progress log
  aloha::aloha progressLog {std::string("./geom_GR_dedup_progress.log")};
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
     auto block = gen();
     auto pivot = block & 0xFF00; //take top 16-bits
     //auto deviation = block & 0xFF; //take bottom 16-bits
     dedupTable.insert(pivot);
  }

  return dedupTable.entries();
}
