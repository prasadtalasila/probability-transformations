#include "block.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include "gmp.h"

pt::generators::block::prbg::prbg(config cf) : cf(cf) {
  double DISCARD_COUNT = 700000;

  gmp_randinit_default (r_state); //initialize r_state with MT algo choices
  gmp_randseed_ui(r_state, cf.seed); //initialize r_state with seed

  mpz_init(rand_Num); //allocate space for rand_Num

  //Initial run to discard non-random start sequence
  for(int i = 0; i < DISCARD_COUNT; ++i)
     mpz_urandomb(rand_Num,r_state,cf.block_size);
}

pt::generators::block::prbg::~prbg() {
  gmp_randclear(r_state);
  mpz_clear(rand_Num);
}

std::vector<uint8_t> pt::generators::block::prbg::next_bytes() {
  mpz_urandomb(rand_Num,r_state,cf.block_size);

  return _mpz_to_vector();
}

pt::generators::block::config pt::generators::block::prbg::read_config() {
  return cf;
}


std::vector<uint8_t> pt::generators::block::prbg::_mpz_to_vector() {
  size_t size = (mpz_sizeinbase (rand_Num, 2) + CHAR_BIT-1) / CHAR_BIT;
  std::vector<uint8_t> rdata(size);

  assert(size == (size_t) cf.block_size/8);
  mpz_export(&rdata[0], &size, 1, 1, 0, 0, rand_Num);

  return rdata;
}

bool pt::generators::block::config::operator==(
      const pt::generators::block::config &other) {
  return std::tie(block_size, seed, algo) ==
         std::tie(other.block_size, other.seed, other.algo);
}
