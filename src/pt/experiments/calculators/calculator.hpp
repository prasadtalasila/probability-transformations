#ifndef CALCULATOR
 #define CALCULATOR

#include "pt/experiments/experiments.hpp"

namespace pt {
  namespace experiments {
    namespace calculators {
      class calculator {
        public:
          calculator(pt::experiments::range_experiment& range_experiment);
          unsigned long long int blocks(float CG = 100.0);
          unsigned int table_size(unsigned int table_size_limit,
            unsigned long long int Nblocks_limit);

        protected:
          //different for cd and gd
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) = 0;

        private:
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

        protected:
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) override;

        private:
          int m, Smd, Si, f;
      };

      class calculator_gd : public calculator {
        public:
          calculator_gd(
            pt::experiments::range_experiment& range_experiment,
            int m = 1024, int Smd = 40, int Spi = 2,
            int Sp = 1023, int Sd = 1, int f = 1);

        protected:
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) override;

        private:
          int m, Smd, Spi, Sp, Sd, f;
      };

      /*
      Common symbols used for the functions are:
      m = block size in bytes
      Smd = meta data of a file in bytes
      N = number of blocks per file
      Si = size of index (a positive integer)
      Sdt = size of deduplication table (a positive integer)
      f = number of files
      CG = compression gain of classic deduplication

      Spi = size of pivot index (a positive integer)
      Sp =  size of pivot (a positive integer)
      Sd =  size of deviation (a positive integer)
      Sgdt = size of generalized deduplication table (a positive integer)
      CGgd = compression gain of generalized deduplication

      gd suffix = functions to be used for generalized deduplication
      */

      //Compression gain of the classic block matching deduplication schemes
      double compression_gain(int m, int Smd, unsigned long long N, int Si,
        int Sdt, int f=1);

      //Compression gain of the generalized block matching deduplication schemes
      double compression_gain_gd(int m, int Smd, unsigned long long N, int Spi,
        int Sp, int Sd, int Sgdt, int f=1);

      //deduplication table size of the classic block matching
      //deduplication schemes for a given compression gain
      int table_size(int m, int Smd, unsigned long long N, int Si,
        double CG, int f=1);

      //deduplication table size of the generalized block matching deduplication
      //schemes for a given compression gain
      unsigned int table_size_gd(int m, int Smd, unsigned long long int N,
        int Spi, int Sp, int Sd, double CGgd, int f=1);

    }
  }
}

#endif
