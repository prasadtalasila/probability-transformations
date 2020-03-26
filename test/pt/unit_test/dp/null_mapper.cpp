#include "pt/helper/create.hpp"
#include "pt/dp/null_mapper.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Eq;
using ::testing::NotNull;

namespace test {
TEST(null_mappper, create) {
  pt::dp::null_mapper null_mapper {};
  ASSERT_THAT(&null_mapper, NotNull());
}

TEST(null_mappper, check_null_mapping) {
  pt::dp::null_mapper null_mapper {};
  size_t data_size = std::pow(2,24);
  auto data = test::create_data(data_size);

  ASSERT_THAT(null_mapper(data), Eq(data));
}

}
