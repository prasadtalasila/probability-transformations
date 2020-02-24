#include <include/xxhash.hpp>

#include <gtest/gtest.h>

/*
Ref: All the following tests have been borrowed from the source of xxhash
available at
https://raw.githubusercontent.com/easyaspi314/xxhash-clean/master/xxhash64-ref.c
*/

TEST(libraries, xxhash) {
  size_t const data_size = 101;
  uint32_t const prime = 0x9E3779B1U;
  uint8_t test_data[data_size];
  uint32_t byte_gen = prime;
  size_t i = 0;

  /* Fill in the test_data buffer with "random" data. */
  for (; i < data_size; ++i) {
      test_data[i] = (uint8_t) (byte_gen >> 24);
      byte_gen *= byte_gen;
  }

  ASSERT_EQ(XXH64(NULL, 0, 0), 0xEF46DB3751D8E999ULL);
  ASSERT_EQ(XXH64(NULL, 0, prime), 0xAC75FDA2929B17EFULL);
  ASSERT_EQ(XXH64(test_data, 1, 0), 0x4FCE394CC88952D8ULL);
  ASSERT_EQ(XXH64(test_data, 1, prime), 0x739840CB819FA723ULL);
  ASSERT_EQ(XXH64(test_data, 14, 0) , 0xCFFA8DB881BC3A3DULL);
  ASSERT_EQ(XXH64(test_data, 14, prime) , 0x5B9611585EFCC9CBULL);
  ASSERT_EQ(XXH64(test_data, data_size, 0) , 0x0EAB543384F878ADULL);
  ASSERT_EQ(XXH64(test_data, data_size, prime) , 0xCAA65939306F1E21ULL);
}
