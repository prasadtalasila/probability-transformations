/*
Deduplication of input following the geometric distribution.
*/

#include <math.h>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

unsigned int geometric_classic_dedup(unsigned int seed, float prob, unsigned int Nblocks);
float compression_gain(int m, int Smd, int N, int Si, int Sdt, int f);
int digits(unsigned int number);

int main() {
  //create header for the data log
  aloha::aloha dataLog {std::string("./geoDedup.log")};
  dataLog.data("seed,probability,N,Sdt");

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
  for (auto Nblocks = 1; Nblocks <= 100000; Nblocks += increment) {
    for (auto prob = 0.1; prob < 0.9; prob += 0.1) {
      for (auto trial = 0; trial < 1; trial++) {
        auto seed = rd();
        Sdt = geometric_classic_dedup(seed, prob, Nblocks);
        CGd = compression_gain(m, Smd, Nblocks, Si, Sdt, f);
        snprintf(str, 100, "%u,%f,%u,%u,%f", seed, prob, Nblocks, Sdt, CGd);
        dataLog.data(str);
      }
    }
    increment = pow(10, digits(Nblocks)-1);
  }

  return 0;
}

unsigned int geometric_classic_dedup(unsigned int seed, float prob, unsigned int Nblocks) {
  std::mt19937_64 gen {seed};
  std::geometric_distribution<> gd {prob};
  pt::dedup::Table dedupTable;

  auto i = Nblocks;
  while (i-- > 0)
    dedupTable.insert(gd(gen));

  return dedupTable.entries();
}
/*
m = block size in bytes
Smd = meta data of a file in bytes
N = number of blocks per file
Si = size of index (a positive integer)
Sdt = size of deduplication table (a positive integer)
f = number of files
*/
float compression_gain(int m, int Smd, int N, int Si, int Sdt, int f=1) {
    float num = m + ((float) Smd / N);
    float den = Si + ((float) Smd / N) + ((float) Sdt / (f*N))*(Si + m);
    return num/den;
}

int digits(unsigned int number) {
  int digits = 0;
  while(number > 0) {
    number = number/10;
    digits++;
  }
  return digits;
}
