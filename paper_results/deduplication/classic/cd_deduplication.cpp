#ifndef DEDUPLICATION
#define DEDUPLICATION
#include "deduplication/deduplication.cpp"
#endif

namespace paper_results {
  namespace dedup {
    namespace cd {
      class cd_deduplication : public deduplication {
        protected:
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) override;
      };
    }
  }
}

float paper_results::dedup::cd::cd_deduplication::compression_gain(
  unsigned long long int Nblocks, int Sdt) {
  auto CGd = pt::experiments::calculators::compression_gain(
    paper_results::m, paper_results::Smd, Nblocks, paper_results::Si,
    Sdt, paper_results::f);
  return CGd;
}
