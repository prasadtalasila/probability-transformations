/*
integer generator from binomial distribution.
*/

#include <random>
#include <tuple>

namespace pt {
  namespace generators {
    namespace std {
      class BinomialDist {
      public:
        //seed for MT64 generator and min,max are the range of numbers for binomial distribution
        BinomialDist(unsigned int seed, unsigned int N, float prob);
        void reset();
        bool operator==(pt::generators::std::BinomialDist &other);
        unsigned int operator()();
        unsigned int operator()(unsigned int steps);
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

pt::generators::std::BinomialDist::BinomialDist(unsigned int seed,
      unsigned int N, float prob) : seed(seed), N(N), prob(prob),
      gen(seed), binomial(N, prob) { }

void pt::generators::std::BinomialDist::reset() {
    gen = ::std::mt19937_64(seed);
    binomial = ::std::binomial_distribution<>(N, prob);
}

bool pt::generators::std::BinomialDist::operator==(
  pt::generators::std::BinomialDist &other) {
    return ::std::tie(seed, N, prob) ==
           ::std::tie(other.seed, other.N, other.prob);
}

unsigned int pt::generators::std::BinomialDist::operator()() {
    return binomial(gen);
}

unsigned int pt::generators::std::BinomialDist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      binomial(gen);
    return binomial(gen);
}
