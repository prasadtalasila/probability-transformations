#include "pt/generators/block/prbg.cpp"

#include <gtest/gtest.h>

void _print_vector_uint8(std::vector<uint8_t> v);

TEST(PRBG, InitializationTest) {
  pt::generators::block::config cf {1024, 0, "mt"};
  pt::generators::block::PRBG prbg {cf};
  SUCCEED();
}

TEST(PRBG, ReadConfig) {
  pt::generators::block::config cf {1024, 0, "mt"};
  pt::generators::block::PRBG prbg {cf};
  ASSERT_TRUE(cf == prbg.read_config());
}

TEST(PRBG, GenerateRandomBytes) {
  pt::generators::block::config cf {1024, 0, "mt"};
  pt::generators::block::PRBG prbg {cf};
  std::vector<uint8_t> rdata = prbg.next_bytes();
  ASSERT_TRUE(rdata.size() == 128);
}

TEST(PRBG, VerifyGeneratedRandomBytes) {
  pt::generators::block::config cf {64, 10, "mt"};
  std::vector<uint8_t> exp_rdata
          {149,92,128,71,215,199,99,55};
  std::vector<uint8_t> rdata;

  pt::generators::block::PRBG prbg {cf};
  rdata = prbg.next_bytes();

  ASSERT_TRUE(rdata.size() == 8);
  ASSERT_TRUE(rdata == exp_rdata);
}

TEST(PRBG, VerifyWithZeroSeed) {
  pt::generators::block::config cf {64, 0, "mt"};
  std::vector<uint8_t> exp_rdata
          {190,118,38,91,73,236,74,41};
  std::vector<uint8_t> rdata;

  pt::generators::block::PRBG prbg {cf};
  rdata = prbg.next_bytes();

  //_print_vector_uint8(rdata);
  ASSERT_TRUE(rdata.size() == 8);
  ASSERT_TRUE(rdata == exp_rdata);
}

TEST(PRBG, Verify1024RandomBits) {
  pt::generators::block::config cf {1024, 0, "mt"};
  std::vector<uint8_t> exp_rdata
          {105, 38, 63, 89,133,  9, 37,147,
           179,205, 26,210, 31,195,152,  6,
             2, 16,224,240,204, 86,153,223,
           212,170,103,198,162, 54,107,114,
           217, 81,117,234,246, 84,164, 62,
           229,225,216,248,189,114,248,121,
           230,193, 76,101, 17,128, 49, 77,
           249, 37,  5, 38,107,235, 32,178,
            10, 33, 10,222, 91, 41, 56,  2,
           236,  1, 76,  8, 43,117,106,129,
           255,126,223,  9,190,174, 24,249,
            11, 87,177,252,182, 63, 61,225,
             0,131,106,140,222, 58,177,226,
            62, 30,171,212,112,185, 74, 40,
            33,250, 14, 47, 13,224, 31,  8,
           139,167,150,155, 77,240, 25,220};
  std::vector<uint8_t> rdata;

  pt::generators::block::PRBG prbg {cf};
  rdata = prbg.next_bytes();

  ASSERT_TRUE(rdata.size() == 128);
  ASSERT_TRUE(rdata == exp_rdata);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


void _print_vector_uint8(std::vector<uint8_t> v) {
  for(uint8_t n : v) {
    printf("%hhu,", n);
  }
  std::cout << '\n';
}
