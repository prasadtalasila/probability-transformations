#include "probtrans/table.cpp"

#include <gtest/gtest.h>

TEST(Table, EmptyTableTest) {
  probtrans::dedup::Table dedupTable;
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(Table, NonEmptyTableTest) {
  probtrans::dedup::Table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
}

TEST(Table, BigTableTest) {
  probtrans::dedup::Table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  ASSERT_TRUE(dedupTable.entries() == 1000);
}

TEST(Table, InsertElementTest) {
  probtrans::dedup::Table dedupTable;
  unsigned int index = dedupTable.insert(10);
  ASSERT_TRUE(index == 10);
}

TEST(Table, InsertExistingElementAgainTest) {
  probtrans::dedup::Table dedupTable;
  unsigned int index = dedupTable.insert(10);
  auto new_index = dedupTable.insert(10);
  ASSERT_EQ(index, new_index);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
