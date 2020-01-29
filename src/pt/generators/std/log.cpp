/*
increment generator produces an arithmetic sequence
*/
#include <cassert>
#include <cmath>
#include <tuple>

#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace generators {
    namespace std {
      class log_dist : public distribution {
      public:
        log_dist(unsigned int base);
        virtual ~log_dist();
        void reset();
        bool operator==(pt::generators::std::log_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int power = 0;
        unsigned int base;
        unsigned long long int multiplier = 1;
      };
    }
  }
}

pt::generators::std::log_dist::log_dist(unsigned int base)
 : base(base) {
   assert(base > 0 &&
     "Invalid base value for log generator");
 }

pt::generators::std::log_dist::~log_dist() { }

void pt::generators::std::log_dist::reset() { }

bool pt::generators::std::log_dist::operator==(
  pt::generators::std::log_dist &other) {
    return ::std::tie(base, power, multiplier) ==
           ::std::tie(other.base, other.power, other.multiplier) ;
}

unsigned int pt::generators::std::log_dist::operator()() {
  auto value = multiplier*(::std::pow(base,power));
  multiplier++;
  if (multiplier % base == 0) {
    multiplier = 1;
    power++;
  }
  return value;
}

unsigned int pt::generators::std::log_dist::operator()(
  unsigned int steps) {
  auto i = steps;
  while (i-- > 1)
    (*this)();
  return (*this)();
}
