/*
integer generator from geometric distribution.
*/

#include <random>
#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class geometric_dist : public distribution {
      public:
        //seed for MT64 generator and prob is the probability for geometric distribution
        geometric_dist(unsigned int seed, float prob);
        virtual ~geometric_dist();
        void reset();
        bool operator==(pt::generators::std::geometric_dist &other);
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

pt::generators::std::geometric_dist::geometric_dist(unsigned int seed, float prob) :
    seed(seed), prob(prob), gen(seed), gd(prob) { }

pt::generators::std::geometric_dist::~geometric_dist() { }

void pt::generators::std::geometric_dist::reset() {
    gen = ::std::mt19937_64(seed);
    gd = ::std::geometric_distribution<>(prob);
}

bool pt::generators::std::geometric_dist::operator==(
  pt::generators::std::geometric_dist &other) {
    return ::std::tie(seed, prob) ==
           ::std::tie(other.seed, other.prob);
}

unsigned int pt::generators::std::geometric_dist::operator()() {
    return gd(gen);
}

unsigned int pt::generators::std::geometric_dist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      gd(gen);
    return gd(gen);
}
