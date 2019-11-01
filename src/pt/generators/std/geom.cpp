/*
integer generator from geometric distribution.
*/

#include <random>
#include <tuple>

#include "pt/generators/std/distribution.cpp"

namespace pt {
  namespace generators {
    namespace std {
      class GeometricDist : public Distribution {
      public:
        //seed for MT64 generator and prob is the probability for geometric distribution
        GeometricDist(unsigned int seed, float prob);
        virtual ~GeometricDist();
        void reset();
        bool operator==(pt::generators::std::GeometricDist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        float prob;
        ::std::mt19937_64 gen;
        ::std::geometric_distribution<> gd;
      };
    }
  }
}

pt::generators::std::GeometricDist::GeometricDist(unsigned int seed, float prob) :
    seed(seed), prob(prob), gen(seed), gd(prob) { }

pt::generators::std::GeometricDist::~GeometricDist() { }

void pt::generators::std::GeometricDist::reset() {
    gen = ::std::mt19937_64(seed);
    gd = ::std::geometric_distribution<>(prob);
}

bool pt::generators::std::GeometricDist::operator==(
  pt::generators::std::GeometricDist &other) {
    return ::std::tie(seed, prob) ==
           ::std::tie(other.seed, other.prob);
}

unsigned int pt::generators::std::GeometricDist::operator()() {
    return gd(gen);
}

unsigned int pt::generators::std::GeometricDist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      gd(gen);
    return gd(gen);
}
