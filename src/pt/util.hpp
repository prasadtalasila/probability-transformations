#ifndef PT_UTIL
 #define PT_UTIL

#include <string>
#include <vector>

namespace pt {
  int digits(unsigned int number);
  double truncate_n_digits(float x, int digits);
  std::string stringify_vector(std::vector<float> v);
  std::vector<std::string> read_from_file(std::string filename);
  void write_to_file(std::vector<std::string> str_vec, std::string filename);

  //This function removes the header line.
  std::vector<std::pair<std::string, unsigned int>> split_string_vector(
    std::vector<std::string> strv);
}

#endif
