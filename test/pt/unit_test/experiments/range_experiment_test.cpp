#include <cmath>
#include <functional>
# include <list>
#include <tuple>
#include <utility>

#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/const.cpp"
#include "pt/generators/std/geom.cpp"
#include "pt/generators/std/increment.cpp"

TEST(range_experiment, create_without_table) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_NE(&range_experiment, nullptr);
}

TEST(range_experiment, create_fail_without_any_generator) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;

  ASSERT_DEATH((pt::experiments::range_experiment {gen}),
    "Not even one generator provided for RangeExperiment");
}

TEST(range_experiment, create_with_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table table1, table2;
  table1.insert(10);
  table2.insert(20);
  std::vector<pt::dedup::Table> deduptables = { table1, table2 };

  pt::experiments::range_experiment range_experiment {gen, deduptables};
  pt::experiments::range_experiment
    range_experiment_single_table {gen, { table1 }};

  ASSERT_NE(&range_experiment, nullptr);
  ASSERT_NE(&range_experiment_single_table, nullptr);
}

TEST(range_experiment, create_fail_with_unequal_vectors) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table table;
  table.insert(10);
  std::vector<pt::dedup::Table> deduptables = { table };

  ASSERT_DEATH((pt::experiments::range_experiment {gen, deduptables}),
    "Unequal number of generators and deduptables \
     provided for RangeExperiment");
}

TEST(range_experiment, fetch_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen2;
  pt::generators::std::BinomialDist binomial2 {0, 100, 0.5};
  pt::generators::std::GeometricDist geom2 {0, 0.5};
  gen2.push_back(binomial);
  gen2.push_back(geom);

  pt::dedup::Table table1, table2, table3;
  table1.insert(10);
  table2.insert(20);
  table3.insert(30);
  std::vector<pt::dedup::Table> deduptables_exp = { table1, table2 };
  std::vector<pt::dedup::Table> deduptables_common_exp = { table3, table3 };

  pt::experiments::range_experiment range_experiment {gen, deduptables_exp};
  pt::experiments::range_experiment
    range_experiment_single_table {gen2, table3};

  auto deduptables = range_experiment.run();
  auto deduptables_common = range_experiment_single_table.run();

  ASSERT_TRUE(compare_tables(deduptables, deduptables_exp));
  ASSERT_TRUE(compare_tables(deduptables_common, deduptables_common_exp));
}

TEST(range_experiment, fetch_table_after_creation_without_table) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::generators::std::GeometricDist geom2 {0, 0.7};
  gen.push_back(binomial);
  gen.push_back(geom);
  gen.push_back(geom2);

  pt::experiments::range_experiment range_experiment {gen};
  auto deduptables = range_experiment.run();

  ASSERT_EQ((unsigned int) deduptables.size(), (unsigned int)3);

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    ASSERT_EQ((unsigned int) itr->entries(), (unsigned int)0);
    itr++;
  }
}

TEST(range_experiment, run_with_one_block) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};

  auto deduptables = range_experiment.run(1);
  int table_size = deduptables.size();
  ASSERT_EQ(table_size , 2);

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    ASSERT_EQ((unsigned int) itr->entries(), (unsigned int)1);
    itr++;
  }
}

TEST(range_experiment, run_one_thread_many_blocks) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist {1};
  gen.push_back(const_dist);

  pt::experiments::range_experiment range_experiment {gen};

  auto deduptables = range_experiment.run(300);
  int table_size = deduptables.size();
  ASSERT_EQ(table_size , 1);

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    ASSERT_EQ((unsigned int) itr->entries(), (unsigned int)1);
    itr++;
  }

  auto itr2 = deduptables.begin();
  while (itr2 != deduptables.end()) {
    auto freq_vector = itr2->frequencies();
    auto freq_actual = *(freq_vector.begin());
    ASSERT_EQ(freq_actual, (unsigned int)300);
    itr2++;
  }
}

TEST(range_experiment, run_many_thread_many_blocks) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist {200};
  unsigned int thread_count = 100;
  unsigned long long int Nblocks = 300;
  for (unsigned int i = 1; i <= thread_count; i++) {
    const_dist = pt::generators::std::const_distribution {i};
    gen.push_back(const_dist);
  }

  pt::experiments::range_experiment range_experiment {gen};

  auto deduptables = range_experiment.run(Nblocks);
  ASSERT_EQ(deduptables.size(), thread_count);

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    ASSERT_EQ((unsigned int) itr->entries(), (unsigned int)1);
    itr++;
  }

  auto itr2 = deduptables.begin();
  while (itr2 != deduptables.end()) {
    auto freq_vector = itr2->frequencies();
    auto freq_actual = *(freq_vector.begin());
    ASSERT_EQ(freq_actual, Nblocks);
    itr2++;
  }
}

TEST(range_experiment, invalid_thread_request) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1};
  unsigned int thread_count = 10;
  unsigned long long int Nblocks = 1;
  for (unsigned int i = 1; i <= thread_count; i++) {
    increment_dist = pt::generators::std::increment_distribution {i};
    gen.push_back(increment_dist);
  }

  pt::experiments::range_experiment range_experiment {gen};

  unsigned int req_threads = 0;
  ASSERT_DEATH(range_experiment.run(req_threads, Nblocks),
    "Not even one thread run was requested for range_experiment object");

  req_threads = thread_count + 1;
  ASSERT_DEATH(range_experiment.run(req_threads, Nblocks),
    "Not enough threads in the present range_experiment object");
}

TEST(range_experiment, run_few_threads_one_block) {
  std::list<pt::generators::std::const_distribution> dist_list ;
  unsigned int thread_count = 6;
  for (unsigned int i = 1; i <= thread_count; i++) {
    dist_list.push_back(pt::generators::std::const_distribution {i});
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());
  pt::experiments::range_experiment range_experiment {gen};

  unsigned long long int Nblocks = 1;
  unsigned int req_threads = 4;
  auto deduptables = range_experiment.run(req_threads, Nblocks);
  ASSERT_EQ(deduptables.size(), thread_count);

  pt::dedup::Table base_table, merged_table;
  std::tie(merged_table, std::ignore) =
    range_experiment.merge_tables(base_table);

  ASSERT_EQ((unsigned int) merged_table.entries(), (unsigned int)4);
}

TEST(range_experiment, run_few_threads_many_blocks) {
  std::list<pt::generators::std::const_distribution> dist_list ;
  unsigned int thread_count = 6;
  for (unsigned int i = 1; i <= thread_count; i++) {
    dist_list.push_back(pt::generators::std::const_distribution {i});
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  pt::experiments::range_experiment range_experiment {gen};

  unsigned long long int Nblocks = 100;
  unsigned int req_threads = 5;
  auto deduptables = range_experiment.run(req_threads, Nblocks);
  ASSERT_EQ(deduptables.size(), thread_count);

  pt::dedup::Table base_table, merged_table;
  std::tie(merged_table, std::ignore) =
    range_experiment.merge_tables(base_table);

  ASSERT_EQ((unsigned int) merged_table.entries(), (unsigned int)5);
}

TEST(range_experiment, merge_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist {2};
  gen.push_back(const_dist);
  gen.push_back(const_dist);

  pt::dedup::Table merged_table, base_table, merged_table_exp, delta_table;
  std::vector<pt::dedup::Table> delta_tables, delta_tables_exp,
    merged_tables_exp;

  base_table.insert(1, 100);
  base_table.insert(2, 200);

  delta_table.insert(1,0);
  delta_table.insert(2,100);
  delta_tables_exp.emplace_back(delta_table);
  delta_tables_exp.emplace_back(delta_table);

  merged_table_exp.insert(1, 100);
  merged_table_exp.insert(2, 400);
  merged_tables_exp.emplace_back(merged_table_exp);
  merged_tables_exp.emplace_back(merged_table_exp);

  pt::experiments::range_experiment range_experiment { gen, base_table };

  range_experiment.run(100);

  std::tie(merged_table, delta_tables) =
    range_experiment.merge_tables(base_table);
  auto merged_tables = range_experiment.run();

  ASSERT_TRUE(merged_table == merged_table_exp);
  ASSERT_TRUE(compare_tables(delta_tables, delta_tables_exp));
  ASSERT_TRUE(compare_tables(merged_tables, merged_tables_exp));
}

TEST(range_experiment, set_table) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist {1};
  gen.push_back(const_dist);
  gen.push_back(const_dist);
  gen.push_back(const_dist);
  pt::experiments::range_experiment range_experiment {gen};

  pt::dedup::Table table;
  table.insert(2);
  table.insert(3);
  table.insert(4);

  range_experiment.run(300);
  range_experiment.set_tables(table);
  auto deduptables = range_experiment.run();

  auto itr = deduptables.begin();
  while (itr != deduptables.end()) {
    auto freq_vector = itr->frequencies();
    for (auto i : freq_vector)
      ASSERT_EQ(i, (unsigned int) 1);
    itr++;
  }
}

TEST(range_experiment, set_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::const_distribution const_dist {1};
  gen.push_back(const_dist);
  gen.push_back(const_dist);
  pt::experiments::range_experiment range_experiment {gen};

  std::vector<pt::dedup::Table> tables_exp;
  pt::dedup::Table table1, table2;
  table1.insert(2);
  table1.insert(3);
  table1.insert(2);
  table2.insert(3);
  tables_exp.push_back(table1);
  tables_exp.push_back(table2);

  range_experiment.run(300);
  range_experiment.set_tables(tables_exp);
  auto tables = range_experiment.run();

  ASSERT_TRUE(compare_tables(tables, tables_exp));
}
