#include "arithmetic.hpp"

namespace pt {
namespace table {
void merge([[maybe_unused]] pt::table_if& base_table, 
  [[maybe_unused]] pt::table_if& merge_table) {
  /*
  for (merge_table.begin(); merge_table.has_next(); ) {
    auto hash_string = merge_table.next();
    double count = 0;
    merge_table.get(hash_string, count);
    auto merge_status = base_table.increment_frequency(hash_string, count);
    if(!merge_status) {
      //add non-existing data block to base_table
      std::vector<uint8_t> data;

      auto base_put = base_table.put()
    }
  }
  */
}

void demerge([[maybe_unused]] pt::table_if& base_table, 
  [[maybe_unused]] pt::table_if& demerge_table) {

}

bool equal([[maybe_unused]] pt::table_if& ref_table, 
  [[maybe_unused]] pt::table_if& verify_table) {
  return true;
}

}
}
