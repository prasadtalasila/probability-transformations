#ifndef PT_UTIL
 #define PT_UTIL

#include <string>
#include <vector>

namespace pt {
  int digits(unsigned int number);
  double truncate_n_digits(float x, int digits);
  std::string stringify_vector(std::vector<float> v);

}

#endif
