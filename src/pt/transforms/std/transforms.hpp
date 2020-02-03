#ifndef STD_TRANSFORMS
 #define STD_TRANSFORMS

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

      class golomb_rice : public transformer {
      public:
        golomb_rice(unsigned int bytes); //number of bytes in deviation
        ::std::pair<unsigned int, unsigned int> decode(unsigned int dataword);
        unsigned int encode(::std::pair<unsigned int, unsigned int> pair);
        //TODO: uncomment the next two methods for latest clang tools
        /*
        virtual ::std::pair<unsigned int, unsigned int> decode(
          unsigned int dataword) override;
        virtual unsigned int encode(
          ::std::pair<unsigned int, unsigned int> pair) override;
        */

      private:
        unsigned int base_mask;       //base mask
        unsigned int dev_mask;        //deviation mask
      };
    }
  }
}

#endif
