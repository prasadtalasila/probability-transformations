/*
integer generator from uniform distribution.
*/

#include <random>
#include <tuple>

#include "pt/generators/std/distribution.cpp"

namespace pt {
  namespace generators {
    namespace std {
      class UniformDist : public Distribution {
      public:
        //seed for MT64 generator and min,max are the range of numbers for uniform distribution
        UniformDist(unsigned int seed, unsigned int min, unsigned int max);
        virtual ~UniformDist();
        void reset();
        bool operator==(pt::generators::std::UniformDist &other);
        virtual unsigned int operator()() override;
        unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int min;
        unsigned int max;
        ::std::mt19937_64 gen;
        ::std::uniform_int_distribution<> uniform;
      };
    }
  }
}

pt::generators::std::UniformDist::UniformDist(unsigned int seed,
    unsigned int min, unsigned int max) :
    seed(seed), min(min), max(max), gen(seed), uniform(min, max) { }

pt::generators::std::UniformDist::~UniformDist() { }

void pt::generators::std::UniformDist::reset() {
    gen = ::std::mt19937_64(seed);
    uniform = ::std::uniform_int_distribution<>(min, max);
}

bool pt::generators::std::UniformDist::operator==(
  pt::generators::std::UniformDist &other) {
    return ::std::tie(seed, min, max) ==
           ::std::tie(other.seed, other.min, other.max);
}

unsigned int pt::generators::std::UniformDist::operator()() {
    return uniform(gen);
}

unsigned int pt::generators::std::UniformDist::operator()(unsigned int steps) {
    auto i = steps;
    while (i-- > 1)
      uniform(gen);
    return uniform(gen);
}
