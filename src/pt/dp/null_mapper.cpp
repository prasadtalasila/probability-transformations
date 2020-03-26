#include "null_mapper.hpp"

namespace pt {
namespace dp {

std::vector<uint8_t> null_mapper::operator()(std::vector<uint8_t>& data) {
  return data;
}

}
}

