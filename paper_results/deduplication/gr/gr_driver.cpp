#include <functional>
#include <thread>

#include "deduplication/gr/binomial.cpp"
#include "deduplication/gr/geom.cpp"
#include "deduplication/gr/poisson.cpp"
#include "deduplication/gr/uniform.cpp"

int main() {
  std::vector<std::thread> thread_vec;

  paper_results::dedup::gd::binomial_dedup binomial;
  paper_results::dedup::gd::geom_dedup geom;
  paper_results::dedup::gd::poisson_dedup poisson;
  paper_results::dedup::gd::uniform_dedup uniform;

  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::gd::binomial_dedup::run,
    &binomial));

  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::gd::geom_dedup::run,
    &geom));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::gd::poisson_dedup::run,
    &poisson));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::gd::uniform_dedup::run,
    &uniform));

  for(auto& t : thread_vec)
    t.join();

  return 0;
}
