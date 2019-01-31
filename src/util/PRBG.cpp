#include "PRBG.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include "gmp.h"

prbg::PRBG::PRBG(prbg_config config) {
  this->config = config;
  double DISCARD_COUNT = 700000;

  gmp_randinit_default (r_state); //initialize r_state with MT algo choices
  gmp_randseed_ui(r_state, config.seed); //initialize r_state with seed

  mpz_init(rand_Num); //allocate space for rand_Num

  //Initial run to discard non-random start sequence
  for(int i = 0; i < DISCARD_COUNT; ++i)
     mpz_urandomb(rand_Num,r_state,config.block_size);
}

prbg::PRBG::~PRBG() {
  gmp_randclear(r_state);
  mpz_clear(rand_Num);
}

std::vector<uint8_t> prbg::PRBG::next_bytes() {
  mpz_urandomb(rand_Num,r_state,config.block_size);

  return _mpz_to_vector();
}

prbg::prbg_config prbg::PRBG::read_config() {
  return config;
}


std::vector<uint8_t> prbg::PRBG::_mpz_to_vector() {
  size_t size = (mpz_sizeinbase (rand_Num, 2) + CHAR_BIT-1) / CHAR_BIT;
  std::vector<uint8_t> rdata(size);

  assert(size == (size_t) config.block_size/8);
  mpz_export(&rdata[0], &size, 1, 1, 0, 0, rand_Num);

  return rdata;
}

bool prbg::prbg_config::operator==(const prbg::prbg_config &other) {
  return std::tie(block_size, seed, algo) ==
         std::tie(other.block_size, other.seed, other.algo);
}
