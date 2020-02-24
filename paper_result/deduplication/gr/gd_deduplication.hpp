#ifndef GD_DEDUPLICATION
 #define GD_DEDUPLICATION

#include "deduplication/deduplication.hpp"

namespace paper_results {
  namespace dedup {
    namespace gd {
      class gd_deduplication : public deduplication {
        protected:
          virtual float compression_gain(unsigned long long int Nblocks,
            int Sdt) override;
      };

      class binomial_dedup : public gd_deduplication {
        public:
          binomial_dedup();
          ~binomial_dedup();

        protected:
          virtual void run_once() override;
      };

      class geom_dedup : public gd_deduplication {
        public:
          geom_dedup();
          ~geom_dedup();

        protected:
          virtual void run_once() override;
      };

      class poisson_dedup : public gd_deduplication {
        public:
          poisson_dedup();
          ~poisson_dedup();

        protected:
          virtual void run_once() override;
      };

      class uniform_dedup : public gd_deduplication {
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