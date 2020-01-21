#include "calculator.cpp"
#include "pt/experiments/util.hpp"

pt::experiments::gen_size::calculator_cd::calculator_cd (
  pt::experiments::range_experiment& range_experiment,
  int m, int Smd, int Si, int f) :
  calculator(range_experiment), m(m), Smd(Smd), Si(Si), f(f) { }

float pt::experiments::gen_size::calculator_cd::compression_gain(
  unsigned long long Nblocks, int Sdt) {
  auto CG = pt::experiments::compression_gain(m, Smd, Nblocks, Si, Sdt, f);

  return CG;
}
