#include "pt/dp/file.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::NotNull;
using ::testing::IsTrue;

namespace test {

TEST(file_src, create) {
  pt::dp::file file {};
  ASSERT_THAT(&file, NotNull());
}

}