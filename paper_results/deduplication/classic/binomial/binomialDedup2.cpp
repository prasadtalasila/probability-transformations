#include "logger.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator_cd.cpp"
#include "pt/generators/std/binomial.cpp"

void run_for_all_Nblocks(
  pt::experiments::range_experiment& range_experiment,
  std::pair<unsigned int, float> binomial_params);
void log_to_files(pt::dedup::Table merged_table,
  unsigned long long int Nblocks,
  std::pair<unsigned int, float> binomial_params,
  paper_results::logger& gain_logger,
  paper_results::logger& pdf_logger,
  paper_results::logger& binomial_logger);

int main() {
  auto binomial_params = paper_results::binomial_parameters();
  for (auto bp_itr : binomial_params) {
    //setup the experiment
    std::list<pt::generators::std::BinomialDist> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      dist_list.push_back(pt::generators::std::BinomialDist
        {i, bp_itr.first, bp_itr.second});
    }

    std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};

    run_for_all_Nblocks(range_experiment, bp_itr);
  }
  return 0;
}


void run_for_all_Nblocks(
  pt::experiments::range_experiment& range_experiment,
  std::pair<unsigned int, float> binomial_params) {

  paper_results::logger gain_logger {"binomial_classic_dedup2.log",
     "seed,N,prob,Nblocks,Sdt,CGd"};

  paper_results::logger pdf_logger {"binomial_classic_pdf2.log",
    "seed,N,prob,Nblocks,pdf"};

  paper_results::logger binomial_logger {"binomial_pdf2.log",
    "seed,N,prob,Nblocks,pdf"};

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

    log_to_files(merged_table, Nblocks, binomial_params,
      gain_logger, pdf_logger, binomial_logger);

    Nblocks_previous = Nblocks;
  }
}

void log_to_files(pt::dedup::Table merged_table,
  unsigned long long int Nblocks,
  std::pair<unsigned int, float> binomial_params,
  paper_results::logger& gain_logger,
  paper_results::logger& pdf_logger,
  paper_results::logger& binomial_logger) {
  //dummy seed created for backward compatibility with log file format
  unsigned int seed = 0;
  char str [100];

  /*
  for (auto itr = merged_table.begin(); itr != merged_table.end(); itr++) {
    std::cout << "N=" << binomial_params.first << ",prob=" <<
      binomial_params.second << ",Nblocks=" <<
      Nblocks << ",element=" << itr->first << ",frequency="
      << itr->second << std::endl;
  }
  std::cout << "----------------------------" << std::endl;
  */
  auto pdf_vector = merged_table.originalPdf();
  //truncate the pdf to few top elements
  if (pdf_vector.size() > paper_results::max_pdf_entries)
    pdf_vector.resize(paper_results::max_pdf_entries);

  snprintf(str, 100, "%u,%u,%f,%llu,", seed,
    binomial_params.first, binomial_params.second, Nblocks);
  std::string pdf_string = pt::stringify_vector(pdf_vector);
  pdf_string.insert(0, str);
  binomial_logger.data(pdf_string);

  pdf_vector = merged_table.pdf();
  //truncate the pdf to few top elements
  if (pdf_vector.size() > paper_results::max_pdf_entries)
    pdf_vector.resize(paper_results::max_pdf_entries);

  snprintf(str, 100, "%u,%u,%f,%llu,", seed,
    binomial_params.first, binomial_params.second, Nblocks);
  pdf_string = pt::stringify_vector(pdf_vector);
  pdf_string.insert(0, str);
  pdf_logger.data(pdf_string);

  auto Sdt = merged_table.entries();
  auto CGd = pt::experiments::calculators::compression_gain(
    paper_results::m, paper_results::Smd, Nblocks, paper_results::Si,
    Sdt, paper_results::f);
  snprintf(str, 100, "%u,%u,%f,%llu,%u,%f",
    seed, binomial_params.first, binomial_params.second, Nblocks, Sdt, CGd);
  gain_logger.data(str);
}
