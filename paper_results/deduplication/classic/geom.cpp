#ifndef CD_DEDUPLICATION
#define CD_DEDUPLICATION
#include "deduplication/classic/cd_deduplication.cpp"
#endif

#include "pt/generators/std/geom.cpp"

namespace paper_results {
  namespace dedup {
    namespace cd {
      class geom_dedup : public cd_deduplication {
        public:
          geom_dedup();
          ~geom_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

paper_results::dedup::cd::geom_dedup::geom_dedup() {
  gain_logger = new paper_results::logger {"geom_classic_dedup.log",
     "seed,probability,Nblocks,Sdt,CGd"};

  pdf_logger = new paper_results::logger  {"geom_classic_pdf.log",
    "seed,probability,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"geom_pdf.log",
    "seed,prob,Nblocks,pdf"};

}

paper_results::dedup::cd::geom_dedup::~geom_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::cd::geom_dedup::run_once() {
  auto pv = paper_results::geom_parameters();
  for (auto prob : pv) {
    std::list<pt::generators::std::geometric_dist> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      dist_list.push_back(pt::generators::std::geometric_dist {i, prob});
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(prob);

    run_for_all_blocks(range_experiment);
  }
}
