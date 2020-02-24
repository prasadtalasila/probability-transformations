#include <gtest/gtest.h>
#include <stdexcept>

#include "pt/table/table.hpp"
#include "pt/util.hpp"

TEST(table, empty_table) {
  pt::table dedupTable;
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(table, non_empty_table) {
  pt::table dedupTable;
  dedupTable.insert(10);
  ASSERT_TRUE(dedupTable.entries() == 1);
}

TEST(table, big_table) {
  pt::table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  ASSERT_TRUE(dedupTable.entries() == 1000);
}

TEST(table, insert_element) {
  pt::table dedupTable;
  bool status = dedupTable.insert(10);
  ASSERT_TRUE(status);
}

TEST(table, insert_existing_element_again) {
  pt::table dedupTable;
  dedupTable.insert(10);
  bool status = dedupTable.insert(10);
  ASSERT_FALSE(status);
}

TEST(table, empty_table_frequencies) {
  pt::table dedupTable;
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 0);
}

TEST(table, non_empty_table_frequencies) {
  pt::table dedupTable;
  dedupTable.insert(10);
  dedupTable.insert(10);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1);
  ASSERT_TRUE(freq_vector.front() == 2);
}

TEST(table, small_table_frequencies) {
  pt::table dedupTable;
  for (auto i = 0; i < 10; i++)
    dedupTable.insert(i);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 10);
  for (auto i : freq_vector)
    ASSERT_TRUE(i == 1);
}

TEST(table, repeat_frequencies) {
  pt::table dedupTable;
  for (auto i = 0; i < 10; i++)
    dedupTable.insert(1000);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1);
  ASSERT_TRUE(freq_vector.front() == 10);
}

TEST(table, big_table_frequencies) {
  pt::table dedupTable;
  for (auto i = 0; i < 1000; i++)
    dedupTable.insert(i);
  auto freq_vector = dedupTable.frequencies();
  ASSERT_TRUE(freq_vector.size() == 1000);
}

TEST(table, empty_table_pdf) {
  pt::table dedupTable;
  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 0);
}

TEST(table, non_empty_table_pdf) {
  pt::table dedupTable;
  dedupTable.insert(10);
  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 1);
  ASSERT_TRUE(pdf_vector.front() == 1);
}

TEST(table, uniform_pdf) {
  pt::table dedupTable;
  for (auto i = 0; i < 10; i++) {
    dedupTable.insert(1000);
    dedupTable.insert(2000);
  }

  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 2);
  ASSERT_FLOAT_EQ(pdf_vector.front(),0.5);
  ASSERT_FLOAT_EQ(pdf_vector.back(),0.5);
}

TEST(table, non_uniform_pdf) {
  pt::table dedupTable;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(10);
  for (auto i = 0; i < 60; i++)
    dedupTable.insert(20);

  auto pdf_vector = dedupTable.pdf();
  ASSERT_TRUE(pdf_vector.size() == 2);
  ASSERT_FLOAT_EQ(pdf_vector.front(),(float) 0.6);
  ASSERT_FLOAT_EQ(pdf_vector.back(),(float) 0.4);
}

TEST(table, empty_table_original_pdf) {
  pt::table dedupTable;
  auto pdf_vector = dedupTable.original_pdf();
  ASSERT_TRUE(pdf_vector.size() == 0);
}

TEST(table, non_uniform_original_pdf) {
  pt::table dedupTable;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(1);
  for (auto i = 0; i < 60; i++)
    dedupTable.insert(5);

  auto pdf_vector = dedupTable.original_pdf();
  ASSERT_TRUE(pdf_vector.size() == 5);
  ASSERT_FLOAT_EQ(pdf_vector.front(),(float) 0.4);
  ASSERT_FLOAT_EQ(pdf_vector.back(),(float) 0.6);
}

TEST(table, find) {
  pt::table dedupTable;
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

TEST(table, iterator_single_element) {
  pt::table dedupTable;
  const unsigned int value = 10;
  dedupTable.insert(value);
  auto itr = dedupTable.begin();
  ASSERT_NE(&itr, nullptr);
  ASSERT_EQ(itr->first, value);
  ASSERT_EQ(itr->second, (const unsigned int) 1);
}

TEST(table, iterator_single_element_repeat) {
  pt::table dedupTable;
  const unsigned int value = 10;
  for (auto i = 0; i < 40; i++)
    dedupTable.insert(value);
  auto itr = dedupTable.begin();
  ASSERT_NE(&itr, nullptr);
  ASSERT_EQ(itr->first, value);
  ASSERT_EQ(itr->second, (const unsigned int) 40);
}

TEST(table, iterator_multiple_element_repeat) {
  pt::table dedupTable;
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

TEST(table, merge_table) {
  pt::table base_table;
  pt::table otable;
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

TEST(table, demerge_table) {
  pt::table base_table;
  pt::table otable;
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

TEST(table, demerge_table_exception) {
  pt::table base_table;
  pt::table otable;
  for (auto i = 0; i < 40; i++) {
    base_table.insert((unsigned int)1);
    base_table.insert((unsigned int)2);
  }
  for (auto i = 0; i < 50; i++)
    otable.insert((unsigned int)1);

  ASSERT_THROW(base_table.demerge(otable), std::invalid_argument);
}

TEST(table, equality) {
  pt::table table1, table2;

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

TEST(table, compare_tables) {
  pt::table table1, table2;
  std::vector<pt::table> vtable1, vtable2;
  table1.insert(1);
  table1.insert(5);
  vtable1.emplace_back(table1);
  ASSERT_FALSE(pt::compare_tables(vtable1, vtable2));

  vtable2.emplace_back(table1);
  ASSERT_TRUE(pt::compare_tables(vtable1, vtable2));

  vtable1.emplace_back(table1);
  vtable2.emplace_back(table1);
  ASSERT_TRUE(pt::compare_tables(vtable1, vtable2));

  vtable1.emplace_back(table1);
  vtable2.emplace_back(table2);
  ASSERT_FALSE(pt::compare_tables(vtable1, vtable2));
}
