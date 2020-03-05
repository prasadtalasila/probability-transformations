#include "arithmetic.hpp"

namespace pt {
namespace table {
void arithmetic::merge([[maybe_unused]] pt::table_if& base_table, 
  [[maybe_unused]] pt::table_if& merge_table) {
  /*
  for (merge_table.begin(); merge_table.has_next(); ) {
    auto hash_string = merge_table.next();
    double count = 0;
    merge_table.get(hash_string, count);
    base_table.increment_frequency(hash_string, count);
  }
  */
}

void arithmetic::demerge([[maybe_unused]] pt::table_if& base_table, 
  [[maybe_unused]] pt::table_if& demerge_table) {

}

bool arithmetic::equal([[maybe_unused]] pt::table_if& ref_table, 
  [[maybe_unused]] pt::table_if& verify_table) {
  return true;
}

}
}
