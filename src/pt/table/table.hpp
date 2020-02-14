#ifndef TABLE
 #define TABLE

#include <map>
#include <vector>

namespace pt {
  class table {
  public:
    table();
    unsigned int entries() const;
    std::vector<float> pdf();
    std::vector<float> original_pdf();
    std::vector<unsigned int> frequencies();
    bool insert(unsigned int block);
    bool insert(unsigned int block, unsigned int frequency);
    std::map<unsigned int, unsigned int>::iterator find(unsigned int block);
    std::map<unsigned int, unsigned int>::const_iterator begin() const;
    std::map<unsigned int, unsigned int>::const_iterator end() const;
    void merge(pt::table otable);
    bool demerge(pt::table otable);
    bool operator==(pt::table other);

  private:
    std::map<unsigned int, unsigned int> deduptable;
    unsigned int hash(unsigned int block);
  };

  bool compare_tables(std::vector<pt::table>& lhs,
    std::vector<pt::table>& rhs);
}

#endif
