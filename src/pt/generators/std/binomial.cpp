/*
integer generator from binomial distribution.
*/

#include <random>
#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class binomial_dist : public distribution {
      public:
        //seed for MT64 generator and min,max are the range of numbers for binomial distribution
        binomial_dist(unsigned int seed, unsigned int N, float prob);
        virtual ~binomial_dist();
        void reset();
        bool operator==(pt::generators::std::binomial_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int N;
        float prob;
        ::std::mt19937_64 gen;
        ::std::binomial_distribution<> binomial;
      };
    }
  }
}

pt::generators::std::binomial_dist::binomial_dist(unsigned int seed,
      unsigned int N, float prob) : seed(seed), N(N), prob(prob),
      gen(seed), binomial(N, prob) { }

pt::generators::std::binomial_dist::~binomial_dist() { }

void pt::generators::std::binomial_dist::reset() {
    gen = ::std::mt19937_64(seed);
    binomial = ::std::binomial_distribution<>(N, prob);
}

bool pt::generators::std::binomial_dist::operator==(
  pt::generators::std::binomial_dist &other) {
    return ::std::tie(seed, N, prob) ==
           ::std::tie(other.seed, other.N, other.prob);
}

unsigned int pt::generators::std::binomial_dist::operator()() {
    return binomial(gen);
}

unsigned int pt::generators::std::binomial_dist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      binomial(gen);
    return binomial(gen);
}
