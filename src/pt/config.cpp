#include "config.hpp"

# include <fstream>

namespace pt {

config::config(std::string filename) {
  std::ifstream infile(filename);
  infile >> json;
  infile.close();
}

void config::load(nlohmann::json new_json_config) {
    json = new_json_config;
}

}