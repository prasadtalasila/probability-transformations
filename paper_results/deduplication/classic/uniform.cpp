#ifndef CD_DEDUPLICATION
#define CD_DEDUPLICATION
#include "deduplication/classic/cd_deduplication.cpp"
#endif

#include "pt/generators/std/uniform.cpp"

namespace paper_results {
  namespace dedup {
    namespace cd {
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

paper_results::dedup::cd::uniform_dedup::uniform_dedup() {
  gain_logger = new paper_results::logger {"uniform_classic_dedup.log",
     "seed,min,max,N,Sdt,CGd"};

  pdf_logger = new paper_results::logger  {"uniform_classic_pdf.log",
    "seed,min,max,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"uniform_pdf.log",
    "seed,min,max,Nblocks,pdf"};

}

paper_results::dedup::cd::uniform_dedup::~uniform_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::cd::uniform_dedup::run_once() {
  auto Maxv = paper_results::uniform_parameters();
  unsigned int min = 0;
  for (auto max : Maxv) {
    std::list<pt::generators::std::uniform_dist> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      dist_list.push_back(pt::generators::std::uniform_dist {i, min, max});
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(min) + "," + std::to_string(max);

    run_for_all_blocks(range_experiment);
  }
}
