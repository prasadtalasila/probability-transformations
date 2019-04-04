/*
integer generator from poisson distribution.
*/

#include <random>
#include <tuple>

namespace pt {
  namespace generators {
    namespace std {
      class PoissonDist {
      public:
        //seed for MT64 generator and prob is the probability for poisson distribution
        PoissonDist(unsigned int seed, unsigned int lambda);
        void reset();
        bool operator==(pt::generators::std::PoissonDist &other);
        unsigned int operator()();
        unsigned int operator()(unsigned int steps);
      private:
        unsigned int seed;
        unsigned int lambda;
        ::std::mt19937_64 gen;
        ::std::poisson_distribution<> poisson;
      };
    }
  }
}

pt::generators::std::PoissonDist::PoissonDist(unsigned int seed,
    unsigned int lambda) : seed(seed), lambda(lambda), gen(seed),
    poisson(lambda) { }

void pt::generators::std::PoissonDist::reset() {
    gen = ::std::mt19937_64(seed);
    poisson = ::std::poisson_distribution<>((double) lambda);
}

bool pt::generators::std::PoissonDist::operator==(
  pt::generators::std::PoissonDist &other) {
    return ::std::tie(seed, lambda) ==
           ::std::tie(other.seed, other.lambda);
}

unsigned int pt::generators::std::PoissonDist::operator()() {
    return poisson(gen);
}

unsigned int pt::generators::std::PoissonDist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      poisson(gen);
    return poisson(gen);
}
