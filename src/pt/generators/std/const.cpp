/*
constant generator produces same number given in constructor
any number of times.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class const_dist : public distribution {
      public:
        const_dist(unsigned int seed);
        virtual ~const_dist();
        void reset();
        bool operator==(pt::generators::std::const_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
      };
    }
  }
}

pt::generators::std::const_dist::const_dist(unsigned int seed)
 : seed(seed) { }

pt::generators::std::const_dist::~const_dist() { }

void pt::generators::std::const_dist::reset() { }

bool pt::generators::std::const_dist::operator==(
  pt::generators::std::const_dist &other) {
    return seed == other.seed;
}

unsigned int pt::generators::std::const_dist::operator()() {
    return seed;
}

unsigned int pt::generators::std::const_dist::operator()(
  [[maybe_unused]] unsigned int steps) {
  return seed;
}
