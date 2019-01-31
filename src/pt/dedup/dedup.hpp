#pragma once

#include <map>

namespace pt {
  namespace dedup {
    class Table {
    public:
      Table();
      unsigned int entries();
      unsigned int insert(unsigned int block);
      void clear();
    private:
      std::map<unsigned int, unsigned int> deduptable;
    };
  }
}
