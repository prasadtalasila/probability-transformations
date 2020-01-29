#pragma once

#include "pt/table/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/util.hpp"

namespace pt {
  namespace experiments {
    namespace calculators {
      class calculator {
        public:
          calculator(pt::experiments::range_experiment& range_experiment);
          unsigned long long int blocks(float CG = 100.0);
          unsigned int table_size(unsigned int table_size_limit,
            unsigned long long int Nblocks_limit);

        private:
          //different for cd and gd
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) = 0;
          unsigned long long int iterate_blocks(float CG, unsigned int threads);
          std::pair<unsigned long long int, unsigned int> iterate_table(
            unsigned int table_size_limit,
            unsigned long long int Nblocks_limit, unsigned int threads);

          pt::experiments::range_experiment& range_experiment;
      };

      class calculator_cd : public calculator {
        public:
          calculator_cd(
            pt::experiments::range_experiment& range_experiment,
            int m = 1024, int Smd = 40, int Si = 2, int f = 1);

        private:
          virtual float compression_gain(
            unsigned long long int Nblocks, int Sdt) override;

          int m, Smd, Si, f;
      };

      class calculator_gd : public calculator {
        public:
          calculator_gd(
            pt::experiments::range_experiment& range_experiment,
            int m = 1024, int Smd = 40, int Spi = 2,
            int Sp = 1023, int Sd = 1, int f = 1);

        private:
          virtual float compression_gain(
            unsigned long long int Nblocks, int Sdt) override;

          int m, Smd, Spi, Sp, Sd, f;
      };
    }
  }
}
