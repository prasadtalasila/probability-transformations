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

#include "pt/generators/std/uniform.cpp"

namespace paper_results {
  namespace dedup {
    namespace gd {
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

paper_results::dedup::gd::uniform_dedup::uniform_dedup() {
  gain_logger = new paper_results::logger {"uniform_GR_Dedup.log",
     "seed,min,max,Nblocks,Sgdt,CGgd"};

  pdf_logger = new paper_results::logger  {"uniform_GR_pdf.log",
    "seed,min,max,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"uniform_pdf_from_GR.log",
    "seed,min,max,Nblocks,pdf"};

}

paper_results::dedup::gd::uniform_dedup::~uniform_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::gd::uniform_dedup::run_once() {
  auto Maxv = paper_results::uniform_parameters();
  unsigned int min = 0;
  for (auto max : Maxv) {
    std::list<paper_results::gr_wrapper> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      pt::generators::std::uniform_dist uniform {i, min, max};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {uniform, gr};
      dist_list.push_back(gr_wrapper);
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(min) + "," + std::to_string(max);

    run_for_all_blocks(range_experiment);
  }
}
