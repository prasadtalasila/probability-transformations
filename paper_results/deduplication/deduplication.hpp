#ifndef DEDUPLICATION
#define DEDUPLICATION


#include <list>
#include <string>

#include "logger.hpp"
#include "pt/table/table.hpp"
#include "pt/experiments/experiments.hpp"

namespace paper_results {
  namespace dedup {
    class deduplication {
      public:
        void run();

      protected:
        virtual void run_once() = 0;
        //different for cd and gd
        virtual float compression_gain(unsigned long long int Nblocks,
          int Sdt) = 0;
        void run_for_all_blocks(
          pt::experiments::range_experiment& range_experiment);
        void log_to_files(pt::table merged_table,
          unsigned long long int Nblocks);

        //paper_results::logger* gain_logger, pdf_logger, native_pdf_logger;
        paper_results::logger* gain_logger;
        paper_results::logger* pdf_logger;
        paper_results::logger* native_pdf_logger;
        std::string params_string;
    };
  }
}

#endif
