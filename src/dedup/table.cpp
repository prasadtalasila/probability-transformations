#include "dedup.hpp"

probtrans::dedup::Table::Table() {

}
unsigned int probtrans::dedup::Table::entries() {
  return deduptable.size();
}

unsigned int probtrans::dedup::Table::insert(unsigned int block) {
    //compute index later using a hash function
    auto index = block;
    deduptable.insert(std::pair<unsigned int,unsigned int>(index, block));
    return index;
}
