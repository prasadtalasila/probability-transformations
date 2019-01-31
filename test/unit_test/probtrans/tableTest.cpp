#include "probtrans/table.cpp"

#include <gtest/gtest.h>

TEST(table, CreateDedupTableTest) {
  probtrans::dedup::table dedupTable;
  ASSERT_TRUE(dedupTable.entries() == 0);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
