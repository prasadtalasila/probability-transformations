/*
Deduplication of input following the geometric distribution.
*/

#include <cmath>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/util.hpp"
#include "pt/experiments/calculators/util.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/poisson.cpp"

void multiple_experiments();
pt::dedup::Table poisson_classic_dedup(unsigned int seed, unsigned int lambda,
                                   unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  std::string log_file = "./paper_results/logs/poisson_classic_dedup.log";
  aloha::aloha dataLog {log_file};
  dataLog.data("seed, lambda, Nblocks, Sdt, CGd");
  dataLog.timestamp_on();

  log_file = "./paper_results/logs/poisson_classic_pdf.log";
  aloha::aloha pdfLog {log_file};
  pdfLog.data("seed,lambda,Nblocks,pdf");

  log_file = "./paper_results/logs/poisson_pdf.log";
  aloha::aloha poissonLog {log_file};
  poissonLog.data("seed,lambda,Nblocks,pdf");

  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Sdt = size of deduplication table (a positive integer)
  f = number of files
  CGd = compression gain of the classic deduplication
  lamba = parameter of poisson distribution
  */
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int Sdt;
  int f=1;
  float CGd;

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
        auto dedupTable = poisson_classic_dedup(seed, lambda, Nblocks);

        auto pdf_vector = dedupTable.originalPdf();
        //truncate the pdf to top-40 elements
        if (pdf_vector.size() > 40)
          pdf_vector.resize(40);

        snprintf(str, 100, "%u,%u,%llu,", seed, lambda, Nblocks);
        std::string pdf_string = pt::stringify_vector(pdf_vector);
        pdf_string.insert(0, str);
        poissonLog.data(pdf_string);

        pdf_vector = dedupTable.pdf();
        //truncate the pdf to top-40 elements
        if (pdf_vector.size() > 40)
          pdf_vector.resize(40);

        snprintf(str, 100, "%u,%u,%llu,", seed, lambda, Nblocks);
        pdf_string = pt::stringify_vector(pdf_vector);
        pdf_string.insert(0, str);
        pdfLog.data(pdf_string);

        Sdt = dedupTable.entries();
        CGd = pt::experiments::calculators::compression_gain(
          m, Smd, Nblocks, Si, Sdt, f);
        snprintf(str, 100, "%u,%u,%llu,%u,%f", seed, lambda, Nblocks, Sdt, CGd);
        dataLog.data(str);
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }
}

pt::dedup::Table poisson_classic_dedup(unsigned int seed, unsigned int lambda,
                                   unsigned long long Nblocks) {
  pt::generators::std::Distribution *gen =
      new pt::generators::std::PoissonDist(seed, lambda);
  pt::dedup::Table dedupTable;

  //one cold run of the random number generator
  gen->operator()(1000);

  auto i = Nblocks;
  while (i-- > 0) {
    dedupTable.insert(gen->operator()());
  }
  delete gen;

  return dedupTable;
}
