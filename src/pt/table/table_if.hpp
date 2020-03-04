#ifndef PT_TABLE_IF_H_
#define PT_TABLE_IF_H_

#include "pt/iterator_if.hpp"
#include "pt/table/pdf_if.hpp"
#include "pt/storage/storage_if.hpp"

#include <string>

namespace pt {
  //this class provides interface for table
  //table uses storage_if and derived classes to wrap
  //the storage operations
  class table_if : public pdf_if, public storage_if {

  };
}

#endif