/*
Deduplication of input following the geometric distribution.
*/

#include <random>

#include "pt/dedup/dedup.hpp"

namespace probtrans {
  namespace small {
    class GeometricDist {
    public:
      //seed for MT64 generator and prob is the probability for geometric distribution
      GeometricDist(unsigned int seed, float prob);
      void run(unsigned int steps);
      probtrans::dedup::Table result();
      void reset();
    private:
      unsigned int seed;
      float prob;
      probtrans::dedup::Table dedupTable;
      std::mt19937_64 gen;
      std::geometric_distribution<> gd;
    };
  }
}

probtrans::small::GeometricDist::GeometricDist(unsigned int seed, float prob) :
    seed(seed), prob(prob), gen(seed), gd(prob) {
      dedupTable = probtrans::dedup::Table();
    }

void probtrans::small::GeometricDist::run(unsigned int steps) {
    auto i = steps;
    while (i-- > 0)
      dedupTable.insert(gd(gen));
}

probtrans::dedup::Table
  probtrans::small::GeometricDist::result() {
    return dedupTable;
  }

void probtrans::small::GeometricDist::reset() {
    gen = std::mt19937_64(seed);
    gd = std::geometric_distribution<>(prob);
}
