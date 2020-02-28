#ifndef PT_UTIL_H_
 #define PT_UTIL_H_

#include <string>
#include <vector>

namespace pt {
  int digits(unsigned int number);
  double truncate_n_digits(const float x, const int digits);
  std::string stringify_vector(const std::vector<float> v);
  std::vector<std::string> read_from_file(const std::string filename);
  void write_to_file(const std::vector<std::string> str_vec, 
    const std::string filename);

  //This function removes the header line.
  std::vector<std::pair<std::string, unsigned int>> split_string_vector(
    std::vector<std::string> strv);
}

#endif
