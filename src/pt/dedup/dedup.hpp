#pragma once

#include <map>

namespace probtrans {
  namespace dedup {
    class Table {
    public:
      Table();
      unsigned int entries();
      unsigned int insert(unsigned int block);
    private:
      std::map<unsigned int, unsigned int> deduptable;
    };
  }
}
