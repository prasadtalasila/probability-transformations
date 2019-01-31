#include "dedup.hpp"

unsigned int probtrans::dedup::table::entries() {
  return 0;
}

unsigned int probtrans::dedup::table::insert(unsigned int block) {
    return block;
}

unsigned int probtrans::dedup::table::lookup(unsigned int index) {
  return index;
}
