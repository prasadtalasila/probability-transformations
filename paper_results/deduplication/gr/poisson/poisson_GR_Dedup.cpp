/*
Deduplication of input following the uniform distribution using Golomb Rice transform function.
*/

#include <cmath>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/util.hpp"
#include "pt/experiments/calculators/util.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/poisson.cpp"
#include "pt/transforms/std/golomb_rice.cpp"

void multiple_experiments();
pt::dedup::Table poisson_GR_dedup(unsigned int seed, unsigned int lambda,
                              unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  std::string log_file = "./paper_results/logs/poisson_GR_Dedup.log";
  aloha::aloha dataLog {log_file};
  dataLog.data("seed,lambda,Nblocks,Sgdt,CGgd");

  log_file = "./paper_results/logs/poisson_GR_pdf.log";
  aloha::aloha pdfLog {log_file};
  pdfLog.data("seed,lambda,Nblocks,pdf");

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
  lamba = parameter of poisson distribution
  */
  int m = 1024;
  int Smd = 40;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 1;
  int Sgdt;
  int f=1;
  float CGgd;
  /*
  Iterate over different input sizes (Nblocks) of binomial distribution and
  different random seeds.
  N = 1,2,..,9,10,20,...,90,100,200,300,...,900,1000,2000,....,10^12
  */
  std::random_device rd;
  int increment = 1;
  char str [100];
  for (unsigned long long Nblocks = 1; Nblocks <= std::pow(10,8); Nblocks += increment) {
    for (unsigned int lambda = 1; lambda <= 100; lambda++) {
      for (auto trial = 0; trial < 5; trial++) {
        auto seed = rd();
        auto dedupTable = poisson_GR_dedup(seed, lambda, Nblocks);
        auto pdf_vector = dedupTable.pdf();
        //truncate the pdf to top-40 elements
        if (pdf_vector.size() > 40)
          pdf_vector.resize(1200);

        snprintf(str, 100, "%u,%u,%llu,", seed, lambda, Nblocks);
        std::string pdf_string = pt::stringify_vector(pdf_vector);
        pdf_string.insert(0, str);
        pdfLog.data(pdf_string);

        Sgdt = dedupTable.entries();
        CGgd = pt::experiments::calculators::compression_gain_gd(
          m, Smd, Nblocks, Spi, Sp, Sd, Sgdt, f);
        snprintf(str, 100, "%u,%u,%llu,%u,%f", seed, lambda, Nblocks, Sgdt, CGgd);
        dataLog.data(str);
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }
}

pt::dedup::Table poisson_GR_dedup(unsigned int seed, unsigned int lambda,
                              unsigned long long Nblocks) {
  pt::generators::std::Distribution *gen =
                                    new pt::generators::std::PoissonDist(seed, lambda);
  pt::dedup::Table dedupTable;
  pt::transforms::std::golomb_rice gr {1}; //one byte deviation

  //one cold run of the random number generator
  gen->operator()(1000);

  auto i = Nblocks;
  while (i-- > 0) {
     auto block = gen->operator()();
     //take top 3 bytes of 4-byte number
     auto pivot = std::get<0>(gr.decode(block));
     dedupTable.insert(pivot);
  }
  delete gen;

  return dedupTable;
}
