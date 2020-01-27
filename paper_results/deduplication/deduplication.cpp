#ifndef DEDUPLICATION
#define DEDUPLICATION
#include "deduplication/deduplication.cpp"
#endif

#include <list>
#include <string>

#include "logger.hpp"
#include "parameters.hpp"
#include "pt/dedup/table.cpp"
#include "pt/experiments/calculators/util.hpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/util.hpp"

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
        void log_to_files(pt::dedup::Table merged_table,
          unsigned long long int Nblocks);

        //paper_results::logger* gain_logger, pdf_logger, native_pdf_logger;
        paper_results::logger* gain_logger;
        paper_results::logger* pdf_logger;
        paper_results::logger* native_pdf_logger;
        std::string params_string;
    };
  }
}

void paper_results::dedup::deduplication::run() {
  for (unsigned int i = 0; i < paper_results::trials; i++)
    run_once();
}

void paper_results::dedup::deduplication::run_for_all_blocks(
  pt::experiments::range_experiment& range_experiment) {
  auto Nblocks_vec = paper_results::Nblocks_vector();
  unsigned int req_threads = 1;

  //incremental iteration over Nblocks vector
  unsigned long long int Nincrement = 1;
  unsigned long long int Nblocks_previous = 0;
  unsigned long long int Nblocks_diff = 1;
  for (auto Nblocks : Nblocks_vec) {
    Nblocks_diff = Nblocks - Nblocks_previous;
    //Nincrement goes from 1 to max_Nincrement
    Nincrement = std::min<unsigned long long int>(
      paper_results::max_Nincrement,
      std::max<unsigned long long int>(1, Nblocks_diff/10));

    //run in sequential mode for small Nblocks
    if (Nblocks_diff <= 1000) {
      req_threads = 1;
    } else {
      req_threads = paper_results::threads;
    }

    //run the experiment
    pt::dedup::Table merged_table;
    auto max_steps = Nblocks_diff / (req_threads*Nincrement);
    for (unsigned long long int steps = 1; steps <= max_steps; steps++) {
      auto table_vec = range_experiment.run(req_threads, Nincrement);
      pt::dedup::Table new_table;
      for (auto table : table_vec) {
        new_table.merge(table);
      }
      merged_table = new_table;
    }

    log_to_files(merged_table, Nblocks);

    Nblocks_previous = Nblocks;
  }
}

void paper_results::dedup::deduplication::log_to_files(
  pt::dedup::Table merged_table, unsigned long long int Nblocks) {

  //dummy seed created for backward compatibility with log file format
  unsigned int seed = 0;

  auto pdf_vector = merged_table.originalPdf();
  //truncate the pdf to few top elements
  if (pdf_vector.size() > paper_results::max_pdf_entries)
    pdf_vector.resize(paper_results::max_pdf_entries);

  auto prefix_string = std::to_string(seed) + "," + params_string + ","
    + std::to_string(Nblocks);
  auto pdf_string = prefix_string + "," + pt::stringify_vector(pdf_vector);
  (*native_pdf_logger)(pdf_string);

  pdf_vector = merged_table.pdf();
  if (pdf_vector.size() > paper_results::max_pdf_entries)
    pdf_vector.resize(paper_results::max_pdf_entries);

  pdf_string = prefix_string + "," + pt::stringify_vector(pdf_vector);
  (*pdf_logger)(pdf_string);

  auto Sdt = merged_table.entries();
  auto CGd = compression_gain(Nblocks, Sdt);
  auto gain_string = prefix_string +  "," + std::to_string(Sdt)
    +  "," + std::to_string(CGd);
  (*gain_logger)(gain_string);
}
