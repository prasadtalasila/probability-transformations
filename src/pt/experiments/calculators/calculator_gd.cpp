#include "calculator.cpp"
#include "pt/experiments/calculators/util.hpp"

pt::experiments::calculators::calculator_gd::calculator_gd (
  pt::experiments::range_experiment& range_experiment,
  int m, int Smd, int Spi, int Sp, int Sd, int f) :
  calculator(range_experiment), m(m), Smd(Smd),
  Spi(Spi), Sp(Sp), Sd(Sd), f(f) { }

float pt::experiments::calculators::calculator_gd::compression_gain(
  unsigned long long Nblocks, int Sdt) {
  auto CG = pt::experiments::calculators::compression_gain_gd(m, Smd, Nblocks,
    Spi, Sp, Sd, Sdt, f);
  return CG;
}
