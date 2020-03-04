#ifndef PT_PDF_IF_H_
#define PT_PDF_IF_H_

#include <vector>

namespace pt{
class pdf_if {
  virtual std::vector<float> pdf() = 0;
  virtual std::vector<float> original_pdf() = 0;
  virtual std::vector<double> frequencies() = 0;
};
}

#endif