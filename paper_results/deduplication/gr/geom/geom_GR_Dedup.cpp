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
#include "pt/transforms/std/golomb_rice.cpp"

void multiple_experiments();
pt::dedup::Table geometric_GR_dedup(unsigned int seed, float prob,
                                unsigned long long Nblocks);

int main() {
  multiple_experiments();
  return 0;
}

void multiple_experiments() {
  //create header for the data log
  std::string log_file = "./paper_results/logs/geom_GR_Dedup.log";
  aloha::aloha dataLog {log_file};
  dataLog.data("seed,probability,Nblocks,Sgdt,CGgd");
  dataLog.timestamp_on();

  log_file = "./paper_results/logs/geom_GR_pdf.log";
  aloha::aloha pdfLog {log_file};
  pdfLog.data("seed,probability,Nblocks,pdf");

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
  int Sd = 1;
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
  for (unsigned long long Nblocks = 1; Nblocks <= std::pow(10,8); Nblocks += increment) {
    for (auto scale = 5; scale > 0; scale--) {
      for (auto prob = std::pow(10, -scale); prob < std::pow(10, 1-scale);
           prob += std::pow(10, -scale)) {
          for (auto trial = 0; trial < 5; trial++) {
            auto seed = rd();
            auto dedupTable = geometric_GR_dedup(seed, prob, Nblocks);
            auto pdf_vector = dedupTable.pdf();
            //truncate the pdf to top-100 elements
            if (pdf_vector.size() > 100)
              pdf_vector.resize(100);

            snprintf(str, 100, "%u,%f,%llu,", seed, prob, Nblocks);
            std::string pdf_string = pt::stringify_vector(pdf_vector);
            pdf_string.insert(0, str);
            pdfLog.data(pdf_string);

            Sgdt = dedupTable.entries();
            CGgd = pt::experiments::calculators::compression_gain_gd(
              m, Smd, Nblocks, Spi, Sp, Sd, Sgdt, f);
            snprintf(str, 100, "%u,%f,%llu,%u,%f", seed, prob, Nblocks, Sgdt, CGgd);
            dataLog.data(str);
          }
      }
    }
    increment = std::pow(10, pt::digits(Nblocks)-1);
  }
}

pt::dedup::Table geometric_GR_dedup(unsigned int seed, float prob,
                                unsigned long long Nblocks) {
  pt::generators::std::GeometricDist gen {seed, prob};
  pt::dedup::Table dedupTable;
  pt::transforms::std::golomb_rice gr {1}; //one byte deviation

  //one cold run of the random number generator
  gen(1000);

  auto i = Nblocks;
  while (i-- > 0) {
     auto block = gen();
     //take top 3 bytes of 4-byte number
     auto pivot = std::get<0>(gr.decode(block));
     dedupTable.insert(pivot);
  }

  return dedupTable;
}
