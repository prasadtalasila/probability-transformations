#pragma once

# include <map>

namespace probtrans {
  namespace dedup {
    class table {
    public:
      unsigned int entries();
      unsigned int insert(unsigned int block);
    private:
      std::map<unsigned int, unsigned int> deduptable;
    };
  }
}
