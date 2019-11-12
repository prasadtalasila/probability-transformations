#pragma once

//#include <cstdio>
#include <float.h>
#include <iterator>
#include <iostream>
#include <math.h>
#include <sstream>
#include <stdio.h>
#include <string>
#include <vector>

int digits(unsigned int number) {
  int digits = 0;
  while(number > 0) {
    number = number/10;
    digits++;
  }
  return digits;
}

//source: https://stackoverflow.com/questions/40618967/truncate-a-floating-point-number-to-the-leading-n-decimal-digits#40620511
double truncate_n_digits(float x, int digits)
{
    if (x==0 || !std::isfinite(x))
        return x;   // good idea stolen from Chux's answer :)

    double l10 = std::log10(fabs(x));
    double scale = std::pow(10.,  floor(l10) + (1 - digits));  // floor rounds towards -Inf
    double scaled = x / scale;
    double scaletrunc = std::trunc(scaled);  // trunc rounds towards zero
    double truncated = scaletrunc * scale;

    return (float) truncated;
}

//source: https://stackoverflow.com/questions/8581832/converting-a-vectorint-to-string
std::string stringify_vector(std::vector<float> v) {
  std::string str;
  std::ostringstream oss;

  if (!v.empty()) {
    std::copy(v.begin(), v.end()-1, std::ostream_iterator<float>(oss, ","));
    oss << v.back();
  }
  oss << std::endl;

  return oss.str();
}
