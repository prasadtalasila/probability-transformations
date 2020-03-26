#include "file.hpp"

#include <fstream>
#include <fcntl.h>    /* open() */
#include <unistd.h>    /* read() */

namespace pt {
namespace dp {
file::file(pt::dp::mapper_if& mapper, std::string filename, size_t chunk_size) : 
  m_chunk_size(chunk_size), m_mapper(mapper) {
  m_infile = new std::ifstream {filename};
  if(!m_infile->is_open()) {
    m_end = true;
  }
}

file::~file() {
  delete m_infile;
}

bool file::end() {
  return m_end;
}

bool file::get([[maybe_unused]] std::vector<uint8_t>& data) {
  return true;
}

}
}
