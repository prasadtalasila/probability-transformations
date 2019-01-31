/*
Deduplication of input following the geometric distribution.
*/

#include <random>

#include "pt/dedup/dedup.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class GeometricDist {
      public:
        //seed for MT64 generator and prob is the probability for geometric distribution
        GeometricDist(unsigned int seed, float prob);
        void run(unsigned int steps);
        pt::dedup::Table result();
        void reset();
      private:
        unsigned int seed;
        float prob;
        pt::dedup::Table dedupTable;
        ::std::mt19937_64 gen;
        ::std::geometric_distribution<> gd;
      };
    }
  }
}

pt::generators::std::GeometricDist::GeometricDist(unsigned int seed, float prob) :
    seed(seed), prob(prob), gen(seed), gd(prob) {
      dedupTable = pt::dedup::Table();
    }

void pt::generators::std::GeometricDist::run(unsigned int steps) {
    auto i = steps;
    while (i-- > 0)
      dedupTable.insert(gd(gen));
}

pt::dedup::Table
  pt::generators::std::GeometricDist::result() {
    return dedupTable;
  }

void pt::generators::std::GeometricDist::reset() {
    gen = ::std::mt19937_64(seed);
    gd = ::std::geometric_distribution<>(prob);
}
