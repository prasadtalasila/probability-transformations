#include "pt/dp/file.hpp"
#include "pt/dp/null_mapper.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>

using ::testing::IsFalse;
using ::testing::IsTrue;
using ::testing::NotNull;

namespace test {

TEST(file_src, create_with_invalid_filename) {
  pt::dp::null_mapper null_mapper {};
  std::string filename = "";

  pt::dp::file file {null_mapper, filename};

  ASSERT_THAT(&file, NotNull());
  ASSERT_THAT(file.end(), IsTrue());
}

TEST(file_src, create_with_valid_filename) {
  pt::dp::null_mapper null_mapper {};
  std::string filename = "test/pt/integration_test/data/small.out";

  pt::dp::file file {null_mapper, filename};

  ASSERT_THAT(&file, NotNull());
  ASSERT_THAT(file.end(), IsFalse());
}

TEST(file_src, read_single_small_block) {
  pt::dp::null_mapper null_mapper {};
  std::string filename = "test/pt/integration_test/data/small.out";
  std::vector<uint8_t> chunk;
  pt::dp::file file {null_mapper, filename};

  auto status = file.get(chunk);

  ASSERT_THAT(status, IsTrue());
  ASSERT_THAT(file.end(), IsTrue());
}

TEST(file_src, read_multiple_blocks) {
  pt::dp::null_mapper null_mapper {};
  std::string filename = "test/pt/integration_test/data/large.out";
  std::vector<uint8_t> chunk;
  pt::dp::file file {null_mapper, filename};
  size_t file_size = 16965;
  size_t chunk_size = 2048;
  size_t total_chunks = std::ceil((float)file_size/(float)chunk_size);

  for (size_t chunk_no = 0; chunk_no < total_chunks; chunk_no++) {

  }
  auto status = file.get(chunk);

  ASSERT_THAT(status, IsTrue());
  ASSERT_THAT(file.end(), IsTrue());
}

}