#include "file.hpp"

#include <algorithm>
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
  m_infile->close();
  delete m_infile;
}

bool file::end() {
  return m_end;
}

bool file::get([[maybe_unused]] std::vector<uint8_t>& data) {
  bool status = false;

  data.resize(m_chunk_size);
  std::fill(data.begin(), data.end(), 0);
  
  m_infile->read((char *)&data[0], sizeof(uint8_t)*m_chunk_size);
  if(m_infile->eof()) {
    m_end = true;
  }
  if(m_infile->gcount() > 0) {
    status = true;
  }

  return status;
}

}
}
