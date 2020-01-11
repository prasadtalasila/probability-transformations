/*
constant generator produces same number given in constructor
any number of times.
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class const_distribution : public Distribution {
      public:
        const_distribution(unsigned int seed);
        virtual ~const_distribution();
        void reset();
        bool operator==(pt::generators::std::const_distribution &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
      };
    }
  }
}

pt::generators::std::const_distribution::const_distribution(unsigned int seed)
 : seed(seed) { }

pt::generators::std::const_distribution::~const_distribution() { }

void pt::generators::std::const_distribution::reset() { }

bool pt::generators::std::const_distribution::operator==(
  pt::generators::std::const_distribution &other) {
    return seed == other.seed;
}

unsigned int pt::generators::std::const_distribution::operator()() {
    return seed;
}

unsigned int pt::generators::std::const_distribution::operator()(
  [[maybe_unused]] unsigned int steps) {
  return seed;
}
