#include "deduplication/classic/cd_deduplication.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"

float paper_results::dedup::cd::cd_deduplication::compression_gain(
  unsigned long long int Nblocks, int Sdt) {
  auto CGd = pt::experiments::calculators::compression_gain(
    paper_results::m, paper_results::Smd, Nblocks, paper_results::Si,
    Sdt, paper_results::f);
  return CGd;
}
