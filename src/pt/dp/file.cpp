#include "file.hpp"

namespace pt {
namespace dp {
bool file::end() {
  return true;
}

std::pair<bool, std::vector<uint8_t>> file::get() {
  return std::pair<bool, std::vector<uint8_t>> {true, std::vector<uint8_t> {}};
}

}
}
