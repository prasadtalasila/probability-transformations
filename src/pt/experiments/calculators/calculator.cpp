#include <cassert>
#include <cmath>
#include <vector>

#include "calculator.hpp"

pt::experiments::calculators::calculator::calculator(
  pt::experiments::range_experiment& range_experiment) :
  range_experiment(range_experiment) { }

/*
The blocks() method monotonically approximates the given CG value from
below and gives the smallest Nblocks which can provide the required CG.
This is the correct behavior.
However, for distributions like "incremental" that have inverse
relationship between compression gain and Nblocks.
*/
unsigned long long int pt::experiments::calculators::calculator::blocks (
  float CG) {
  //empty tables of range experiment
  range_experiment.set_tables(pt::dedup::Table {});
  auto table_vec = range_experiment.run();
  unsigned int threads = table_vec.size();

  return iterate_blocks(CG, threads);
}

/*
This function correctly estimates the number of required Nblocks to
produce the specified deduplication table size only for
experiments which produce non-constant and non-decreasing
deduplication tables.
For this reason, this method can't be used on constant distribution.
*/
unsigned int pt::experiments::calculators::calculator::table_size(
  unsigned int table_size_limit,
  unsigned long long int Nblocks_limit) {

  //empty tables of range experiment
  range_experiment.set_tables(pt::dedup::Table {});
  auto table_vec = range_experiment.run();
  unsigned int threads = table_vec.size();

  unsigned long long int Nblocks_est;
  unsigned int table_entries;
  std::tie(Nblocks_est, table_entries) =
    iterate_table(table_size_limit, Nblocks_limit, threads);

  int table_size_diff = (int) table_size_limit - table_entries;
  assert(table_size_diff < (int) threads &&
    "Not possible to attain the necessary table size limit within \
the given Nblocks_limit");

  return Nblocks_est;
}


//private methods
//iterate over the experiment to estimate the number of blocks
unsigned long long int pt::experiments::calculators::calculator::iterate_blocks(
  float CG, unsigned int threads) {

  unsigned long long int Nblocks_est, Nblocks_est_tmp;
  unsigned int Nincrement = std::pow(10,3);
  int Sdt = 0;
  float CG_est;
  pt::dedup::Table low_table, high_table;

  Nblocks_est = 0;
  while (Nincrement > 0) {
    range_experiment.set_tables(low_table);
    while ( true ) {
      range_experiment.run(Nincrement);
      std::tie(high_table, std::ignore) =
        range_experiment.merge_tables(low_table);
      Sdt = high_table.entries();
      Nblocks_est_tmp = Nblocks_est + threads*Nincrement;
      CG_est = compression_gain(Nblocks_est_tmp, Sdt);
      if (CG - CG_est > 0.1 ) {
        low_table = high_table;
        Nblocks_est += Nincrement*threads;
      } else {
        break;
      }
    }
    Nincrement = Nincrement/10;
  }
  return Nblocks_est;
}

//iterate over the experiment to estimate the number of blocks
std::pair<unsigned long long int, unsigned int>
  pt::experiments::calculators::calculator::iterate_table(
    unsigned int table_size_limit, unsigned long long int Nblocks_limit,
    unsigned int threads) {

  unsigned long long int Nblocks_est = 0;
  unsigned int Nincrement = std::pow(10,3);
  pt::dedup::Table low_table, high_table;

  while (Nincrement > 0) {
    range_experiment.set_tables(low_table);
    while (Nblocks_est <= Nblocks_limit) {
      range_experiment.run(Nincrement);
      std::tie(high_table, std::ignore) =
        range_experiment.merge_tables(low_table);
      int table_size_diff = (int) table_size_limit - high_table.entries();

      if (table_size_diff > 0) {
        low_table = high_table;
        Nblocks_est += Nincrement*threads;
      } else if (table_size_diff == 0) {
        low_table = high_table;
        Nblocks_est += Nincrement*threads;
        break;
      } else {
        break;
      }
    }
    Nincrement = Nincrement/10;
  }
  return std::pair<unsigned long long int, unsigned int>(
    Nblocks_est, low_table.entries());
  }
