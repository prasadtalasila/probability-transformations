#include "deduplication/gr/gd_deduplication.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"

float paper_results::dedup::gd::gd_deduplication::compression_gain(
  unsigned long long int Nblocks, int Sdt) {
  auto CGd = pt::experiments::calculators::compression_gain_gd(
    paper_results::m, paper_results::Smd, Nblocks, paper_results::Spi,
    paper_results::Sp, paper_results::Sd, Sdt, paper_results::f);
  return CGd;
}
