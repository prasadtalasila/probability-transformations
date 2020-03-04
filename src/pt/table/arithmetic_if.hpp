#ifndef PT_TABLE_ARITHMETIC_IF_H_
#define PT_TABLE_ARITHMETIC_IF_H_

#include "pt/table/table_if.hpp"

namespace pt {
namespace table {
class arithmetic_if {
  public:
    bool merge(pt::table_if& base_table, pt::table_if& merge_table);
    bool demerge(pt::table_if& base_table, pt::table_if& demerge_table);
    bool equal(pt::table_if& ref_table, pt::table_if& verify_table);
};
}
}

#endif