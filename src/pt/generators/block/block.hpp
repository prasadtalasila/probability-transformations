#ifndef BLOCK_DISTRIBUTION
 #define BLOCK_DISTRIBUTION

#include <gmp.h>

#include <string>
#include <vector>

namespace pt {
  namespace generators {
    namespace block {

      struct config {
        unsigned int block_size;  //in bits
        unsigned long int seed;
        std::string algo;

        bool operator==(const config &other);
      };

      //pseudo random block generator (prbg) based on GNU's GMP library
      class prbg {
        public:
          prbg(config cf);
          ~prbg();
          std::vector<uint8_t> next_bytes();
          config read_config();

        private:
          std::vector<uint8_t> _mpz_to_vector();
          config cf;
          mpz_t rand_Num;
          gmp_randstate_t r_state;
      };

    }
  }
}

#endif
