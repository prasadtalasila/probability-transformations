#include <iostream>
#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"
#include "util.hpp"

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
  bool status = dedupTable.insert(10);
  ASSERT_TRUE(status);
}

TEST(Table, InsertExistingElementAgainTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  bool status = dedupTable.insert(10);
  ASSERT_FALSE(status);
}

TEST(Table, ClearTableTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
  dedupTable.clear();
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(Table, EmptyTableFrequenciesTest) {
  pt::dedup::Table dedupTable;
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 0);
}

TEST(Table, NonEmptyTableFrequenciesTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  dedupTable.insert(10);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1);
  ASSERT_TRUE(freq_vector.front() == 2);
}

TEST(Table, SmallTableFrequenciesTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 10; i++)
    dedupTable.insert(i);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 10);
  for (auto i : freq_vector)
    ASSERT_TRUE(i == 1);
}

TEST(Table, RepeatFrequenciesTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 10; i++)
    dedupTable.insert(1000);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1);
  ASSERT_TRUE(freq_vector.front() == 10);
}

TEST(Table, BigTableFrequenciesTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1000);
}

TEST(Table, EmptyTablePDFTest) {
  pt::dedup::Table dedupTable;
  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 0);
}

TEST(Table, NonEmptyTablePDFTest) {
  pt::dedup::Table dedupTable;
  dedupTable.insert(10);
  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 1);
  ASSERT_TRUE(pdf_vector.front() == 1);
}

TEST(Table, UniformPDFTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 10; i++) {
    dedupTable.insert(1000);
    dedupTable.insert(2000);
  }

  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 2);
  ASSERT_FLOAT_EQ(pdf_vector.front(),0.5);
  ASSERT_FLOAT_EQ(pdf_vector.back(),0.5);
}

TEST(Table, NonUniformPDFTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(10);
  for (auto i = 0; i < 60; i++)
    dedupTable.insert(20);

  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 2);
  ASSERT_FLOAT_EQ(pdf_vector.front(),(float) 0.6);
  ASSERT_FLOAT_EQ(pdf_vector.back(),(float) 0.4);
}

TEST(Table, EmptyTableOriginalPDFTest) {
  pt::dedup::Table dedupTable;
  auto pdf_vector = dedupTable.originalPdf();
  ASSERT_TRUE(pdf_vector.size() == 0);
}

TEST(Table, NonUniformOriginalPDFTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(1);
  for (auto i = 0; i < 60; i++)
    dedupTable.insert(5);

  auto pdf_vector = dedupTable.originalPdf();
  ASSERT_TRUE(pdf_vector.size() == 5);
  ASSERT_FLOAT_EQ(pdf_vector.front(),(float) 0.4);
  ASSERT_FLOAT_EQ(pdf_vector.back(),(float) 0.6);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
