#pragma once

#include <map>
#include <vector>

namespace pt {
  namespace dedup {
    class Table {
    public:
      Table();
      unsigned int entries() const;
      std::vector<float> pdf();
      std::vector<float> originalPdf();
      std::vector<unsigned int> frequencies();
      bool insert(unsigned int block);
      bool insert(unsigned int block, unsigned int frequency);
      std::map<unsigned int, unsigned int>::iterator find(unsigned int block);
      std::map<unsigned int, unsigned int>::const_iterator begin() const;
      std::map<unsigned int, unsigned int>::const_iterator end() const;
      void merge(pt::dedup::Table otable);
      bool demerge(pt::dedup::Table otable);
      bool operator==(Table other);

    private:
      std::map<unsigned int, unsigned int> deduptable;
      unsigned int hash(unsigned int block);
    };
  }
}
