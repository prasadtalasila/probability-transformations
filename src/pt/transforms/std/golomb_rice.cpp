/*
Golomb Rice transformation function
*/
#include <utility>

#include "pt/transforms/transformer.cpp"

namespace pt {
  namespace transforms {
    namespace std {
      class golomb_rice : public transformer {
      public:
        golomb_rice(unsigned int bytes); //number of bytes in deviation
        ::std::pair<unsigned int, unsigned int> decode(unsigned int dataword);
        unsigned int encode(::std::pair<unsigned int, unsigned int> pair);

      private:
        unsigned int base_mask;       //base mask
        unsigned int dev_mask;        //deviation mask
      };
    }
  }
}

pt::transforms::std::golomb_rice::golomb_rice(unsigned int bytes) {
    base_mask = (~0) << (8*bytes);
    dev_mask = ~base_mask;
}

::std::pair<unsigned int, unsigned int>
      pt::transforms::std::golomb_rice::decode(unsigned int dataword) {
    auto base = dataword & base_mask;
    auto dev = dataword & dev_mask;
    ::std::pair<unsigned int, unsigned int> pair(base,dev);
    return pair;
}

unsigned int
  pt::transforms::std::golomb_rice::encode(
  ::std::pair<unsigned int, unsigned int> pair) {
    auto base = ::std::get<0>(pair);
    auto dev = ::std::get<1>(pair);
    auto dataword = base & dev;
    return dataword;
}
