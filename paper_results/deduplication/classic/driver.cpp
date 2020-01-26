#include <functional>
#include <thread>

#include "deduplication/classic/binomial.cpp"
#include "deduplication/classic/geom.cpp"
#include "deduplication/classic/poisson.cpp"
#include "deduplication/classic/uniform.cpp"

int main() {
  std::vector<std::thread> thread_vec;

  paper_results::dedup::binomial_dedup binomial;
  paper_results::dedup::geom_dedup geom;
  paper_results::dedup::poisson_dedup poisson;
  paper_results::dedup::uniform_dedup uniform;

  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::binomial_dedup::run, 
    &binomial));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::geom_dedup::run, 
    &geom));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::poisson_dedup::run, 
    &poisson));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::uniform_dedup::run, 
    &uniform));

  for(auto& t : thread_vec)
    t.join();
  
  return 0;
}
