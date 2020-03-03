#include "pt/table/table.hpp"
#include "pt/unit_test/test_double/storage/mock_storage.hpp"

#include "gtest/gtest.h"

TEST(table, create) {
  test::mock_storage mock_storage {};

  pt::table table(mock_storage);

  ASSERT_NE(&table, nullptr);
}
