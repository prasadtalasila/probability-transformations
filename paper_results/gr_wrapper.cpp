#include <tuple>

#include <pt/generators/std/distribution.hpp>
#include "pt/transforms/std/golomb_rice.cpp"

namespace paper_results {
  class gr_wrapper : public pt::generators::std::Distribution {
  public:
    gr_wrapper(pt::generators::std::Distribution& distribution,
      pt::transforms::std::golomb_rice gr);
    virtual unsigned int operator()() override;
    virtual unsigned int operator()(unsigned int steps) override;

  private:
    pt::generators::std::Distribution& distribution;
    pt::transforms::std::golomb_rice gr;
  };
}

paper_results::gr_wrapper::gr_wrapper(
  pt::generators::std::Distribution& distribution,
  pt::transforms::std::golomb_rice gr) :
  distribution(distribution), gr(gr) { }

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
