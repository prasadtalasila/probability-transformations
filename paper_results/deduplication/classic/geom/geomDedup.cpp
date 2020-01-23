/*
Deduplication of input following the geometric distribution.
*/

#include <cmath>
#include <random>
#include <aloha/aloha.hpp>

#include "pt/util.hpp"
#include "pt/experiments/calculators/util.hpp"
#include "pt/dedup/table.cpp"
#include "pt/generators/std/geom.cpp"

void multiple_experiments();
pt::dedup::Table geometric_classic_dedup(unsigned int seed, float prob,
                                     unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  std::string log_file = "./paper_results/logs/geom_classic_dedup.log";
  aloha::aloha dataLog {log_file};
  dataLog.data("seed,probability,Nblocks,Sdt,CGd");
  dataLog.timestamp_on();

  log_file = "./paper_results/logs/geom_classic_pdf.log";
  aloha::aloha pdfLog {log_file};
  pdfLog.data("seed,probability,Nblocks,pdf");

  log_file = "./paper_results/logs/geom_pdf.log";
  aloha::aloha geomLog {log_file};
  geomLog.data("seed,prob,Nblocks,pdf");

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
  for (unsigned long long Nblocks = 1; Nblocks <= std::pow(10,8); Nblocks += increment) {
    for (auto scale = 5; scale > 0; scale--) {
      for (auto prob = std::pow(10, -scale); prob < std::pow(10, 1-scale);
           prob += std::pow(10, -scale)) {
          for (auto trial = 0; trial < 5; trial++) {
            auto seed = rd();
            auto dedupTable = geometric_classic_dedup(seed, prob, Nblocks);

            auto pdf_vector = dedupTable.originalPdf();
            //truncate the pdf to top-100 elements
            if (pdf_vector.size() > 100)
              pdf_vector.resize(100);

            snprintf(str, 100, "%u,%f,%llu,", seed, prob, Nblocks);
            std::string pdf_string = pt::stringify_vector(pdf_vector);
            pdf_string.insert(0, str);
            geomLog.data(pdf_string);

            pdf_vector = dedupTable.pdf();
            //truncate the pdf to top-100 elements
            if (pdf_vector.size() > 100)
              pdf_vector.resize(100);

            snprintf(str, 100, "%u,%f,%llu,", seed, prob, Nblocks);
            pdf_string = pt::stringify_vector(pdf_vector);
            pdf_string.insert(0, str);
            pdfLog.data(pdf_string);

            Sdt = dedupTable.entries();
            CGd = pt::experiments::calculators::compression_gain(
              m, Smd, Nblocks, Si, Sdt, f);
            snprintf(str, 100, "%u,%f,%llu,%u,%f", seed, prob, Nblocks, Sdt, CGd);
            dataLog.data(str);
          }
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }
}

pt::dedup::Table geometric_classic_dedup(unsigned int seed, float prob,
                                     unsigned long long Nblocks) {
  pt::generators::std::GeometricDist gen {seed, prob};
  pt::dedup::Table dedupTable;

  //one cold run of the random number generator
  gen(1000);

  auto i = Nblocks;
  while (i-- > 0) {
    dedupTable.insert(gen());
  }

  return dedupTable;
}
