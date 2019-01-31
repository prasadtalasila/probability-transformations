#include "probtrans/table.cpp"

#include <gtest/gtest.h>

TEST(table, EmptyTableTest) {
  probtrans::dedup::table dedupTable;
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(table, NonEmptyTableTest) {
  probtrans::dedup::table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
}

TEST(table, BigTableTest) {
  probtrans::dedup::table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  ASSERT_TRUE(dedupTable.entries() == 1000);
}

TEST(table, InsertElementTest) {
  probtrans::dedup::table dedupTable;
  unsigned int index = dedupTable.insert(10);
  ASSERT_TRUE(index == 10);
}

TEST(table, InsertExistingElementAgainTest) {
  probtrans::dedup::table dedupTable;
  unsigned int index = dedupTable.insert(10);
  auto new_index = dedupTable.insert(10);
  ASSERT_EQ(index, new_index);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
