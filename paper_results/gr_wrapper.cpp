#include <tuple>

#include "gr_wrapper.hpp"

paper_results::gr_wrapper::gr_wrapper(
  pt::generators::std::distribution& distribution,
  pt::transforms::std::golomb_rice gr) :
  distribution(distribution), gr(gr) { }

void paper_results::gr_wrapper::reset() { }

unsigned int paper_results::gr_wrapper::operator()() {
  unsigned int base;
  auto dataword = distribution();
  std::tie(base, std::ignore) = gr.decode(dataword);
  return base;
}

unsigned int paper_results::gr_wrapper::operator()(unsigned int steps) {
  unsigned int base;
  auto dataword = distribution(steps);
  std::tie(base, std::ignore) = gr.decode(dataword);
  return base;
}
