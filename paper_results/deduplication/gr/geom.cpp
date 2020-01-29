#ifndef DEDUPLICATION
#define DEDUPLICATION
#include "deduplication/deduplication.cpp"
#endif

#ifndef GD_DEDUPLICATION
#define GD_DEDUPLICATION
#include "deduplication/gr/gd_deduplication.cpp"
#endif

#ifndef GR_WRAPPER
#define GR_WRAPPER
#include "gr_wrapper.cpp"
#endif

#include "pt/generators/std/geom.cpp"

namespace paper_results {
  namespace dedup {
    namespace gd {
      class geom_dedup : public gd_deduplication {
        public:
          geom_dedup();
          ~geom_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

paper_results::dedup::gd::geom_dedup::geom_dedup() {
  gain_logger = new paper_results::logger {"geom_GR_Dedup.log",
     "seed,probability,Nblocks,Sgdt,CGgd"};

  pdf_logger = new paper_results::logger  {"geom_GR_pdf.log",
    "seed,probability,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"geom_pdf_from_GR.log",
    "seed,prob,Nblocks,pdf"};

}

paper_results::dedup::gd::geom_dedup::~geom_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::gd::geom_dedup::run_once() {
  auto pv = paper_results::geom_parameters();
  for (auto prob : pv) {
    std::list<paper_results::gr_wrapper> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      pt::generators::std::geometric_dist geom {i, prob};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {geom, gr};
      dist_list.push_back(gr_wrapper);
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(prob);

    run_for_all_blocks(range_experiment);
  }
}
