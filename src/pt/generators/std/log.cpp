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
      class log_distribution : public Distribution {
      public:
        log_distribution(unsigned int base);
        virtual ~log_distribution();
        void reset();
        bool operator==(pt::generators::std::log_distribution &other);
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

pt::generators::std::log_distribution::log_distribution(unsigned int base)
 : base(base) {
   assert(base > 0 &&
     "Invalid base value for log generator");
 }

pt::generators::std::log_distribution::~log_distribution() { }

void pt::generators::std::log_distribution::reset() { }

bool pt::generators::std::log_distribution::operator==(
  pt::generators::std::log_distribution &other) {
    return ::std::tie(base, power, multiplier) ==
           ::std::tie(other.base, other.power, other.multiplier) ;
}

unsigned int pt::generators::std::log_distribution::operator()() {
  auto value = multiplier*(::std::pow(base,power));
  multiplier++;
  if (multiplier % base == 0) {
    multiplier = 1;
    power++;
  }
  return value;
}

unsigned int pt::generators::std::log_distribution::operator()(
  unsigned int steps) {
  auto i = steps;
  while (i-- > 1)
    (*this)();
  return (*this)();
}
