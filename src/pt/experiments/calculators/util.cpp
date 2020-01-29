#include "calculator.hpp"

double pt::experiments::calculators::compression_gain(
  int m, int Smd, unsigned long long N, int Si, int Sdt, int f) {
  double num = m + ((double) Smd / N);
  float den = Si + ((double) Smd / N) + ((double) Sdt / (f*N))*(Si + m);
  return num/den;
}

double pt::experiments::calculators::compression_gain_gd(
  int m, int Smd, unsigned long long N, int Spi,
  int Sp, int Sd, int Sgdt, int f) {
  double num = m + ((double) Smd / N);
  double den = Spi + Sd + ((double) Smd / N) +
    ((double) Sgdt / (f*N))*(Spi + Sp);
  return num/den;
}

int pt::experiments::calculators::table_size(
  int m, int Smd, unsigned long long N, int Si, double CG, int f) {
  double multiplier1 = ((double) (f*N)/(Si + m));
  double multiplier2 = ((double) ((m + Smd/N)/CG) - (Smd/N) - Si);
  int Sdt = (int) (multiplier1 * multiplier2);
  return Sdt;
}

unsigned int pt::experiments::calculators::table_size_gd(
  int m, int Smd, unsigned long long int N,
  int Spi, int Sp, int Sd, double CGgd, int f) {
  double multiplier1 = ((double) (f*N)/(Spi + Sp));
  double multiplier2 = ((double) ((m + Smd/N)/CGgd) - (Smd/N) - Spi - Sd);
  unsigned int Sgdt = (unsigned int) (multiplier1 * multiplier2);
  return Sgdt;
}
