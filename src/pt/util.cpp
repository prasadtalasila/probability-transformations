#include <cassert>
#include <cmath>
#include <fstream>
#include <iterator>
#include <sstream>
#include <tuple>

#include "util.hpp"

int pt::digits(unsigned int number) {
  int digits = 0;
  while(number > 0) {
    number = number/10;
    digits++;
  }
  return digits;
}

//source: https://stackoverflow.com/questions/40618967/truncate-a-floating-point-number-to-the-leading-n-decimal-digits#40620511
double pt::truncate_n_digits(float x, int digits)
{
    if (x==0 || !std::isfinite(x))
        return x;   // good idea stolen from Chux's answer :)

    double l10 = std::log10(fabs(x));
    double scale = std::pow(10.,  std::floor(l10) + (1 - digits));  // floor rounds towards -Inf
    double scaled = x / scale;
    double scaletrunc = std::trunc(scaled);  // trunc rounds towards zero
    double truncated = scaletrunc * scale;

    return (float) truncated;
}

//source: https://stackoverflow.com/questions/8581832/converting-a-vectorint-to-string
std::string pt::stringify_vector(std::vector<float> v) {
  std::string str;
  std::ostringstream oss;

  if (!v.empty()) {
    std::copy(v.begin(), v.end()-1, std::ostream_iterator<float>(oss, ","));
    oss << v.back();
  }
  oss << std::endl;

  return oss.str();
}

std::vector<std::string> pt::read_from_file(std::string filename) {
  std::ifstream infile(filename);

  if(!infile.is_open()) {
    assert(infile.is_open() && "file does not exist");
  }

  std::string str;
  std::vector<std::string> file_contents;
  while (std::getline(infile, str)) {
    file_contents.push_back(str);
  }
  infile.close();

  return file_contents;
}

void pt::write_to_file(std::vector<std::string> str_vec,
  std::string filename) {
  std::ofstream out(filename);
  for(auto str : str_vec) {
    out << str << std::endl;
  }
  out.close();
}

std::vector<std::pair<std::string, unsigned int>> pt::split_string_vector(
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
  return vec;
}
