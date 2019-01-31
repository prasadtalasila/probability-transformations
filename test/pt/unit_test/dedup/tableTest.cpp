#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"

TEST(Table, EmptyTableTest) {
  pt::dedup::Table dedupTable;
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(Table, NonEmptyTableTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
}

TEST(Table, BigTableTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  ASSERT_TRUE(dedupTable.entries() == 1000);
}

TEST(Table, InsertElementTest) {
  pt::dedup::Table dedupTable;
  unsigned int index = dedupTable.insert(10);
  ASSERT_TRUE(index == 10);
}

TEST(Table, InsertExistingElementAgainTest) {
  pt::dedup::Table dedupTable;
  unsigned int index = dedupTable.insert(10);
  auto new_index = dedupTable.insert(10);
  ASSERT_EQ(index, new_index);
}

TEST(Table, ClearTableTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
  dedupTable.clear();
  ASSERT_TRUE(dedupTable.entries() == 0);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
