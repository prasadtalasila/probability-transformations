#include "include/json.hpp"

# include <fstream>
#include <string>
#include <iostream>

namespace pt {

class config {
  public:
    config(std::string filename = "config/default/config.json");
  template<typename T>
    std::pair<bool, T> get(std::string param_name);

  private:
    nlohmann::json json;
};

config::config(std::string filename) {
  std::ifstream infile(filename);
  infile >> json;
  infile.close();
}

template<typename T>
  std::pair<bool, T> config::get(std::string param_name) {
  T t;
  bool validity = false;
  try {
    t = json[param_name].get<T>();
    validity = true;
  } catch(std::exception& e) {
    //do nothing
    //let the validity be false
  }
  
  return std::pair<bool, T> {validity, t};
}

}
