#include <functional>
#include <thread>

#include "deduplication/classic/binomial.cpp"
#include "deduplication/classic/geom.cpp"
#include "deduplication/classic/poisson.cpp"
#include "deduplication/classic/uniform.cpp"

int main() {
  std::vector<std::thread> thread_vec;

  paper_results::dedup::cd::binomial_dedup binomial;
  paper_results::dedup::cd::geom_dedup geom;
  paper_results::dedup::cd::poisson_dedup poisson;
  paper_results::dedup::cd::uniform_dedup uniform;

  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::cd::binomial_dedup::run, 
    &binomial));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::cd::geom_dedup::run, 
    &geom));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::cd::poisson_dedup::run, 
    &poisson));
  thread_vec.emplace_back(std::thread(
    &paper_results::dedup::cd::uniform_dedup::run, 
    &uniform));

  for(auto& t : thread_vec)
    t.join();
  
  return 0;
}
