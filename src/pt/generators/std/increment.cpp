/*
increment generator produces an arithmetic sequence
*/

#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class increment_dist : public distribution {
      public:
        increment_dist(unsigned int seed, unsigned int increment = 1);
        virtual ~increment_dist();
        void reset();
        bool operator==(pt::generators::std::increment_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int increment;
        unsigned int current_value;
      };
    }
  }
}

pt::generators::std::increment_dist::increment_dist(
  unsigned int seed, unsigned int increment)
 : seed(seed), increment(increment), current_value(seed) { }

pt::generators::std::increment_dist::~increment_dist() { }

void pt::generators::std::increment_dist::reset() {
  current_value = seed;
}

bool pt::generators::std::increment_dist::operator==(
  pt::generators::std::increment_dist &other) {
    return seed == other.seed;
}

unsigned int pt::generators::std::increment_dist::operator()() {
  current_value = current_value + increment;
  return current_value;
}

unsigned int pt::generators::std::increment_dist::operator()(
  unsigned int steps) {
  current_value = current_value + steps*increment;
  return current_value;
}
