#include <cassert>
#include <cmath>
#include <vector>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "util.hpp"

namespace pt {
  namespace experiments {
    /*
    This function correctly estimates the number of required Nblocks to
    produce the specified deduplication table size only for
    experiments which produce non-constant and non-decreasing
    deduplication tables.
    */
    unsigned long long int generation_size(
      pt::experiments::range_experiment range_experiment,
      unsigned int table_size_limit,
      unsigned long long int Nblocks_limit) {
      unsigned long long int Nblocks_est = 0;
      unsigned int Nincrement = std::pow(10,3);
      pt::dedup::Table base_table, low_table, high_table;

      std::tie(base_table, std::ignore) =
        range_experiment.merge_tables(base_table);
      assert(base_table.entries() < table_size_limit &&
        "Invalid arguments");

      range_experiment.set_tables(base_table);
      auto table_vec = range_experiment.run();
      unsigned int threads = table_vec.size();

      //iterate over the experiment to estimate the number of blocks
      low_table = base_table;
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
    int table_size_diff = (int) table_size_limit - low_table.entries();
    assert(table_size_diff == 0 &&
      "Not possible to attain the necessary table size limit within \
the given Nblocks_limit");
    return Nblocks_est;
    }

    /*
    This function correctly estimates the number of required Nblocks to
    produce the specified deduplication table size only for
    experiments which produce non-constant and non-decreasing
    deduplication tables.
    This function is for classic deduplication.
    */
    unsigned long long int generation_size_cg_classic(
      pt::experiments::range_experiment range_experiment,
      float CG = 100.0, int m = 1024, int Smd = 40, int Si = 2, int f = 1) {

      unsigned long long int Nblocks_est, Nblocks_est_tmp;
      unsigned int Nincrement = std::pow(10,3);
      float CG_est = 0.1;
      int Sdt = 0;
      pt::dedup::Table base_table, low_table, high_table;

      //empty tables of range experiment
      range_experiment.set_tables(base_table);
      auto table_vec = range_experiment.run();
      unsigned int threads = table_vec.size();

      //run the experiment once to get a valid CG value
      Nblocks_est = 1;
      range_experiment.run(Nblocks_est);
      CG_est = compression_gain(m, Smd, Nblocks_est, Si, Sdt, f);

      //iterate over the experiment to estimate the number of blocks
      low_table = base_table;
      while (Nincrement > 0) {
        range_experiment.set_tables(low_table);
        while ( true ) {
          range_experiment.run(Nincrement);
          std::tie(high_table, std::ignore) =
            range_experiment.merge_tables(low_table);
          Sdt = high_table.entries();
          Nblocks_est_tmp = Nblocks_est + threads*Nincrement;
          CG_est = compression_gain(m, Smd, Nblocks_est_tmp, Si, Sdt, f);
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
  }
}
