#pragma once
/*
Interface for transforms
*/
#include <utility>

namespace pt {
  namespace transforms {
    namespace std {
      class transformer {
      public:
        virtual ::std::pair<unsigned int, unsigned int> decode(
          unsigned int dataword) = 0;
        virtual unsigned int encode(
          ::std::pair<unsigned int, unsigned int> pair) = 0;
      };
    }
  }
}
