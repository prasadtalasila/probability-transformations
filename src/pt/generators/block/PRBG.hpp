#pragma once

#include <string>
#include <vector>
#include "gmp.h"

namespace prbg {

struct prbg_config {
  unsigned int block_size;  //in bits
  unsigned long int seed;
  std::string algo;

  bool operator==(const prbg_config &other);
};

//pseudo random block generator (PRBG) based on GNU's GMP library
class PRBG {
  public:
    PRBG(prbg_config config);
    ~PRBG();
    std::vector<uint8_t> next_bytes();
    prbg_config read_config();

  private:
    std::vector<uint8_t> _mpz_to_vector();
    prbg_config config;
    mpz_t rand_Num;
    gmp_randstate_t r_state;
};
}
