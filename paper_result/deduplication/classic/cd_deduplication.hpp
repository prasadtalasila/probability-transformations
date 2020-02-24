#ifndef CD_DEDUPLICATION
 #define CD_DEDUPLICATION

#include "deduplication/deduplication.hpp"

namespace paper_results {
  namespace dedup {
    namespace cd {
      class cd_deduplication : public deduplication {
        protected:
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) override;
      };

      class binomial_dedup : public cd_deduplication {
        public:
          binomial_dedup();
          ~binomial_dedup();

        protected:
          virtual void run_once() override;
      };

      class geom_dedup : public cd_deduplication {
        public:
          geom_dedup();
          ~geom_dedup();

        protected:
          virtual void run_once() override;
      };

      class poisson_dedup : public cd_deduplication {
        public:
          poisson_dedup();
          ~poisson_dedup();

        protected:
          virtual void run_once() override;
      };

      class uniform_dedup : public cd_deduplication {
        public:
          uniform_dedup();
          ~uniform_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

#endif
