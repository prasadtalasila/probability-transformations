#ifndef CD_DEDUPLICATION
#define CD_DEDUPLICATION
#include "deduplication/classic/cd_deduplication.cpp"
#endif

#include "pt/generators/std/binomial.cpp"

namespace paper_results {
  namespace dedup {
    namespace cd {
      class binomial_dedup : public cd_deduplication {
        public:
          binomial_dedup();
          ~binomial_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

paper_results::dedup::cd::binomial_dedup::binomial_dedup() {
  gain_logger = new paper_results::logger {"binomial_classic_dedup.log",
     "seed,N,prob,Nblocks,Sdt,CGd"};

  pdf_logger = new paper_results::logger  {"binomial_classic_pdf.log",
    "seed,N,prob,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"binomial_pdf.log",
    "seed,N,prob,Nblocks,pdf"};

}

paper_results::dedup::cd::binomial_dedup::~binomial_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::cd::binomial_dedup::run_once() {
  auto binomial_params = paper_results::binomial_parameters();
  for (auto bp_itr : binomial_params) {
    //setup the experiment
    std::list<pt::generators::std::binomial_dist> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      dist_list.push_back(pt::generators::std::binomial_dist
        {i, bp_itr.first, bp_itr.second});
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(bp_itr.first) + ","
      + std::to_string(bp_itr.second);

    run_for_all_blocks(range_experiment);
  }
}
