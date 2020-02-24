#ifndef TD_COLLECTOR
 #define TD_COLLECTOR

#include <string>
#include <vector>

class collector {
  public:
    static void store(std::string str);
    static std::vector<std::string> get();
    static void clear();

    static std::vector<std::string> str_vec;
};

/*
void collector::store(std::string str) {
  str_vec.push_back(str);
}

std::vector<std::string> collector::get() {
  return str_vec;
}
*/
#endif
