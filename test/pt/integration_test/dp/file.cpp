#include "pt/dp/file.hpp"
#include "pt/dp/null_mapper.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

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

TEST(file_src, create_and_read_file) {
  pt::dp::null_mapper null_mapper {};
  std::string filename = "";

  pt::dp::file file {null_mapper, filename};

  ASSERT_THAT(&file, NotNull());
  ASSERT_THAT(file.end(), IsTrue());
}

}