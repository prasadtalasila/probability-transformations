#include <cassert>
#include <cmath>
#include <vector>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"

namespace pt {
  namespace experiments {
    /*
    This function correctly estimates the generation size only for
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
  }
}
