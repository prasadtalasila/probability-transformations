#include "dedup.hpp"

pt::dedup::Table::Table() {

}
unsigned int pt::dedup::Table::entries() {
  return deduptable.size();
}

unsigned int pt::dedup::Table::insert(unsigned int block) {
    //compute index later using a hash function
    auto index = block;
    deduptable.insert(std::pair<unsigned int,unsigned int>(index, block));
    return index;
}

void pt::dedup::Table::clear() {
    deduptable.clear();
}
