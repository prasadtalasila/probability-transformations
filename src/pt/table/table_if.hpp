#ifndef PT_TABLE_IF_H
#define PT_TABLE_IF_H

#include "pt/iterator_if.hpp"
#include "pt/table/pdf_if.hpp"
#include "pt/storage/storage_if.hpp"

#include <string>

namespace pt {
  //this class provides interface for table
  //table uses storage_if and derived classes to wrap
  //the storage operations
  class table_if : public iterator_if<std::string>, public pdf_if, public storage_if {

  };
}

#endif