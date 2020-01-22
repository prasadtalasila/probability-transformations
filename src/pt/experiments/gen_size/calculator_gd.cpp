#include "calculator.cpp"
#include "pt/experiments/util.hpp"

pt::experiments::gen_size::calculator_gd::calculator_gd (
  pt::experiments::range_experiment& range_experiment,
  int m, int Smd, int Spi, int Sp, int Sd, int f) :
  calculator(range_experiment), m(m), Smd(Smd),
  Spi(Spi), Sp(Sp), Sd(Sd), f(f) { }

float pt::experiments::gen_size::calculator_gd::compression_gain(
  unsigned long long Nblocks, int Sdt) {
  auto CG = pt::experiments::compression_gain_gd(m, Smd, Nblocks,
    Spi, Sp, Sd, Sdt, f);
  /*
  std::cout << "generalized: m=" << m << ",Smd=" << Smd
    << ",Nblocks=" << Nblocks << ",Spi=" << Spi
    << ",Sp=" << Sp << ",Sd=" << Sd << ",Sdt=" << Sdt << ",f=" << f
    << ",CG="<< CG << std::endl;
  */
  return CG;
}
