#ifndef PT_TABLE_ARITHMETIC_H_
#define PT_TABLE_ARITHMETIC_H_

#include "pt/table/table_if.hpp"

namespace pt {
//merge the entries of two tables into the base table.
//Returns: true when merge is successful
//  false   otherwise
bool table_merge(pt::table_if& base_table, pt::table_if& merge_table);

//demerge the entries of demerge_table from base_table. and store the
//result in base_table. Aborts demerge process when the frequency of a 
//  hash_string in demerge_table is greater than that of the base_table.
//Returns: true   when the demerge is successful
//      false     otherwise
bool table_demerge(pt::table_if& base_table, pt::table_if& demerge_table);

//Returns: true when the hash_string and frequency of all the elements
// is equal in both the tables.
// otherwise, returns false.
bool table_equality(pt::table_if& ref_table, pt::table_if& verify_table);

}

#endif