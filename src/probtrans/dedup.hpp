#pragma once

# include <set>

namespace probtrans {
  namespace dedup {
    class table {
    public:
      unsigned int entries();
      unsigned int insert(unsigned int block);
      unsigned int lookup(unsigned int index);
    };
  }
}
