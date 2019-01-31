#include "dedup.hpp"

unsigned int probtrans::dedup::table::entries() {
  return deduptable.size();
}

unsigned int probtrans::dedup::table::insert(unsigned int block) {
    //compute index later using a hash function
    auto index = block;
    deduptable.insert(std::pair<unsigned int,unsigned int>(index, block));
    return index;
}
