#include "config.hpp"

# include <fstream>

namespace pt {

config::config(std::string filename) {
  std::ifstream infile(filename);
  infile >> m_json;
  infile.close();
}

void config::load(nlohmann::json new_json_config) {
    m_json = new_json_config;
}

}