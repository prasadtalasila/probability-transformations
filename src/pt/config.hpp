#ifndef PT_CONFIG_H
#define PT_CONFIG_H

#include "include/json.hpp"

# include <fstream>
#include <string>

namespace pt {

class config {
  public:
    config(std::string filename = "config/default/config.json");
  template<typename T>
    std::pair<bool, T> get(std::string param_name);
    void load(nlohmann::json new_json_config);

  private:
    nlohmann::json json;
};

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

#endif