#include <fstream>

#include "gen_size/classic/gs_classic.hpp"

void write_to_file(std::vector<std::string> str_vec, std::string filename) {
  std::ofstream out(filename);
  for(auto str : str_vec) {
    out << str << std::endl;
  }
  out.close();
}

int main() {
  paper_results::gen_size::classic::binomial binomial;
  auto str_vec = binomial.estimate();
  auto filename = "paper_results/logs/gen_size/classic/binomial.out";
  write_to_file(str_vec, filename);

  return 0;
}
