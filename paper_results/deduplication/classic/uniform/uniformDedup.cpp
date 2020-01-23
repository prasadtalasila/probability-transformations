/*
Deduplication of input following the geometric distribution.
*/

#include <cmath>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/util.hpp"
#include "pt/experiments/calculators/util.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/uniform.cpp"

void multiple_experiments();
pt::dedup::Table uniform_classic_dedup(unsigned int seed, unsigned int min,
                                   unsigned int max, unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  std::string log_file = "./paper_results/logs/uniform_classic_dedup.log";
  aloha::aloha dataLog {log_file};
  dataLog.data("seed,min,max,N,Sdt,CGd");
  dataLog.timestamp_on();

  log_file = "./paper_results/logs/uniform_classic_pdf.log";
  aloha::aloha pdfLog {log_file};
  pdfLog.data("seed,min,max,Nblocks,pdf");

  log_file = "./paper_results/logs/uniform_pdf.log";
  aloha::aloha uniformLog {log_file};
  uniformLog.data("seed,min,max,Nblocks,pdf");

  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Sdt = size of deduplication table (a positive integer)
  f = number of files
  CGd = compression gain of the classic deduplication
  min = minimum number for the range of uniform distribution
  */
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int Sdt;
  int f=1;
  float CGd;
  auto min = 0;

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
  for (unsigned long long Nblocks = 1; Nblocks <= std::pow(10,8); Nblocks += increment) {
    for (auto scale = 5; scale >= 1; scale = scale - 1) {
      for (unsigned int max = std::pow(10, scale); max < std::pow(10, scale+1);
           max += std::pow(10, scale)) {
          for (auto trial = 0; trial < 5; trial++) {
            auto seed = rd();
            auto dedupTable = uniform_classic_dedup(seed, min, max, Nblocks);

            auto pdf_vector = dedupTable.originalPdf();
            //truncate the pdf to top-500 elements
            if (pdf_vector.size() > 500)
              pdf_vector.resize(500);

            snprintf(str, 100, "%u,%u,%u,%llu,", seed, min, max, Nblocks);
            std::string pdf_string = pt::stringify_vector(pdf_vector);
            pdf_string.insert(0, str);
            uniformLog.data(pdf_string);

            pdf_vector = dedupTable.pdf();
            //truncate the pdf to top-500 elements
            if (pdf_vector.size() > 500)
              pdf_vector.resize(500);

            snprintf(str, 100, "%u,%u,%u,%llu,", seed, min, max, Nblocks);
            pdf_string = pt::stringify_vector(pdf_vector);
            pdf_string.insert(0, str);
            pdfLog.data(pdf_string);

            Sdt = dedupTable.entries();
            CGd = pt::experiments::calculators::compression_gain(
              m, Smd, Nblocks, Si, Sdt, f);
            snprintf(str, 100, "%u,%u,%u,%llu,%u,%f", seed, min, max, Nblocks, Sdt, CGd);
            dataLog.data(str);
          }
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }
}

pt::dedup::Table uniform_classic_dedup(unsigned int seed, unsigned int min,
                                   unsigned int max,
                                   unsigned long long Nblocks) {
  pt::generators::std::UniformDist gen {seed, min, max};
  pt::dedup::Table dedupTable;

  //one cold run of the random number generator
  gen(1000);

  auto i = Nblocks;
  while (i-- > 0) {
    dedupTable.insert(gen());
  }

  return dedupTable;
}
