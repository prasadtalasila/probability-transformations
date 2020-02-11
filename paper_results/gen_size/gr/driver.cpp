#include <functional>
#include <thread>

#include "gen_size/gr/gs_gr.hpp"
#include "pt/util.hpp"

void estimate_in_thread(paper_results::gen_size::gs_iface& gs,
  std::string filename);

int main() {
  std::vector<std::thread> thread_vec;

  /*
  paper_results::gen_size::gr::binomial binomial;
  paper_results::gen_size::gr::geom geom;
  paper_results::gen_size::gr::poisson poisson;
  */
  paper_results::gen_size::gr::uniform uniform;

  /*
  thread_vec.emplace_back(std::thread(estimate_in_thread,
    std::ref(binomial), "paper_results/logs/gen_size/gr/binomial.out"));
  thread_vec.emplace_back(std::thread(estimate_in_thread,
    std::ref(geom), "paper_results/logs/gen_size/gr/geom.out"));
  thread_vec.emplace_back(std::thread(estimate_in_thread,
    std::ref(poisson), "paper_results/logs/gen_size/gr/poisson.out"));
  */
  thread_vec.emplace_back(std::thread(estimate_in_thread,
    std::ref(uniform), "paper_results/logs/gen_size/gr/uniform.out"));

  for(auto& t : thread_vec) {
    t.join();
  }

  return 0;
}

void estimate_in_thread(paper_results::gen_size::gs_iface& gs,
  std::string filename) {
  auto str_vec = gs.estimate();
  pt::write_to_file(str_vec, filename);
  return;
}
