#ifndef PT_TABLE_ARITHMETIC_IF_H
#define PT_TABLE_ARITHMETIC_IF_H

namespace pt {
namespace table {
class arithmetic_if {
  public:
    bool merge(pt::table& base_table, pt::table& merge_table);
    bool demerge(pt::table& base_table, pt::table& demerge_table);
    bool operator==(pt::table& ref_table, pt::table& verify_table);
};
}
}

#endif