#ifndef GEN_SIZE_IT
 #define GEN_SIZE_IT

#include <string>
#include <tuple>
#include <vector>

//Note: this function removes the header line.
std::vector<std::pair<std::string, unsigned int>> split_string_vector(
  std::vector<std::string> strv) {
  std::vector<std::pair<std::string, unsigned int>> vec;
  auto strv_itr = strv.begin();
  strv_itr++;
  while (strv_itr != strv.end()) {
    auto str = *strv_itr;
    auto prefix = str.substr(0, str.rfind(","));
    int gs = (unsigned int) std::stoi(
      str.substr(str.rfind(",")+1, str.size()));
    vec.push_back(std::make_pair(prefix, gs));
    strv_itr++;
  }
  for (auto element : vec) {
    std::cout << element.first << std::endl;
    std::cout << element.second << std::endl;
  }  
  return vec;
}

#endif
