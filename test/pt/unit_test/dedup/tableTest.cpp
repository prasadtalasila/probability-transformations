#include <iostream>
#include <gtest/gtest.h>
#include <stdexcept>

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

TEST(Table, FindTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(1);
  for (auto i = 0; i < 60; i++)
    dedupTable.insert(2);
  dedupTable.insert(5);

  auto itr = dedupTable.find(1);
  ASSERT_EQ(itr->second, (unsigned int) 40);
  itr = dedupTable.find(2);
  ASSERT_EQ(itr->second, (unsigned int) 60);
  itr = dedupTable.find(5);
  ASSERT_EQ(itr->second, (unsigned int) 1);
}

TEST(Table, IteratorSingleElementTest) {
  pt::dedup::Table dedupTable;
  const unsigned int value = 10;
  dedupTable.insert(value);
  auto itr = dedupTable.begin();
  ASSERT_NE(&itr, nullptr);
  ASSERT_EQ(itr->first, value);
  ASSERT_EQ(itr->second, (const unsigned int) 1);
}

TEST(Table, IteratorSingleElementRepeatTest) {
  pt::dedup::Table dedupTable;
  const unsigned int value = 10;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(value);
  auto itr = dedupTable.begin();
  ASSERT_NE(&itr, nullptr);
  ASSERT_EQ(itr->first, value);
  ASSERT_EQ(itr->second, (const unsigned int) 40);
}

TEST(Table, IteratorMultipleElementRepeatTest) {
  pt::dedup::Table dedupTable;
  for (auto i = 0; i < 40; i++) {
    dedupTable.insert(1);
    dedupTable.insert(2);
  }
  dedupTable.insert(5);
  auto itr = dedupTable.begin();
  while (itr != dedupTable.end()) {
    ASSERT_EQ(itr->second, (dedupTable.find(itr->first))->second);
    itr++;
  }
}

TEST(Table, MergeTableTest) {
  pt::dedup::Table base_table;
  pt::dedup::Table otable;
  for (auto i = 0; i < 40; i++) {
    base_table.insert(1);
    base_table.insert(2);
  }
  for (auto i = 0; i < 10; i++) {
    otable.insert(3);
    otable.insert(4);
  }

  base_table.merge(otable);

  auto itr = otable.begin();
  while (itr != otable.end()) {
    ASSERT_EQ((base_table.find(itr->first))->second, itr->second);
    itr++;
  }
}

TEST(Table, DemergeTableTest) {
  pt::dedup::Table base_table;
  pt::dedup::Table otable;
  for (auto i = 0; i < 40; i++) {
    base_table.insert((unsigned int)1);
    base_table.insert((unsigned int)2);
  }
  for (auto i = 0; i < 10; i++)
    otable.insert((unsigned int)1);

  auto status = base_table.demerge(otable);
  ASSERT_TRUE(status);
  ASSERT_EQ((base_table.find((unsigned int)1))->second, (unsigned int)30);
  ASSERT_EQ((base_table.find((unsigned int)2))->second, (unsigned int)40);
}

TEST(Table, DemergeTableExceptionTest) {
  pt::dedup::Table base_table;
  pt::dedup::Table otable;
  for (auto i = 0; i < 40; i++) {
    base_table.insert((unsigned int)1);
    base_table.insert((unsigned int)2);
  }
  for (auto i = 0; i < 50; i++)
    otable.insert((unsigned int)1);

  ASSERT_THROW(base_table.demerge(otable), std::invalid_argument);
}

TEST(Table, EqualityTest) {
  pt::dedup::Table table1, table2;

  table1.insert(1);
  table1.insert(5);
  table2.insert(1);
  table2.insert(5);
  ASSERT_TRUE(table1 == table2);

  table1.insert(1);
  table1.insert(5);
  table2.insert(2);
  table2.insert(5);
  ASSERT_FALSE(table1 == table2);
}
