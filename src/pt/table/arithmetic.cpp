#include "arithmetic.hpp"

namespace pt {
namespace {
//check whether the demerge is even possible
bool demerge_validity(pt::table_if& base_table, pt::table_if& demerge_table) {
  bool status = true;

  for (demerge_table.begin(); demerge_table.has_next(); ) {
    auto hash_string = demerge_table.next();
    double demerge_count = 0;
    double base_count = 0;
    demerge_table.get(hash_string, demerge_count);
    base_table.get(hash_string, base_count);
    if (demerge_count > base_count) {
      status = false;
      break;
    }
  }
  return status;
}
}

bool table_merge(pt::table_if& base_table, pt::table_if& merge_table) {
  bool status = false;
  bool blocks_stored = merge_table.blocks_stored();
  if (base_table.blocks_stored() == merge_table.blocks_stored()) {
    status = true;
    for (merge_table.begin(); merge_table.has_next(); ) {
      auto hash_string = merge_table.next();
      double count = 0;
      merge_table.get(hash_string, count);
      if(blocks_stored) {
        std::vector<uint8_t> data;
        merge_table.get(hash_string, data);
        base_table.put(data, count);
      } else {
        base_table.put(hash_string, count);
      }
    }
  }
  return status;
}

bool table_demerge(pt::table_if& base_table, pt::table_if& demerge_table) {
  bool status = demerge_validity(base_table, demerge_table);

  //proceed with the demerge
  if (status) {
    for (demerge_table.begin(); demerge_table.has_next(); ) {
      auto hash_string = demerge_table.next();
      double demerge_count = 0;
      demerge_table.get(hash_string, demerge_count);
      base_table.remove(hash_string, demerge_count);
    }
  }
  return status;
}

bool table_equality(pt::table_if& ref_table, pt::table_if& verify_table) {
  bool status = false;

  if (ref_table.blocks_stored() == verify_table.blocks_stored()) {
    auto ref_keys = ref_table.keys();
    auto verify_keys = verify_table.keys();
    if (ref_keys == verify_keys) {
      status = true;
      for (ref_table.begin(); ref_table.has_next(); ) {
        auto hash_string = ref_table.next();
        double ref_count = 0;
        double verify_count = 0;
        ref_table.get(hash_string, ref_count);
        verify_table.get(hash_string, verify_count);
        if(ref_count != verify_count) {
          status = false;
          break;
        }
      }
    }
  }
  return status;
}

}
