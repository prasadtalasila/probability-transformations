#pragma once

#include <map>
#include <vector>

namespace pt {
  namespace dedup {
    class Table {
    public:
      Table();
      void clear();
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
      //TODO: demerge method
      //void demerge(pt::dedup::Table otable);
      bool operator==(Table other);

    private:
      std::map<unsigned int, unsigned int> deduptable;
      unsigned int hash(unsigned int block);
    };

    /*
    Compression gain of the classic block matching deduplication schemes
    m = block size in bytes
    Smd = meta data of a file in bytes
    N = number of blocks per file
    Si = size of index (a positive integer)
    Sdt = size of deduplication table (a positive integer)
    f = number of files
    */
    double compression_gain(int m, int Smd, unsigned long long N, int Si, int Sdt, int f=1) {
        double num = m + ((double) Smd / N);
        float den = Si + ((double) Smd / N) + ((double) Sdt / (f*N))*(Si + m);
        return num/den;
    }

    /*
    Compression gain of the generalized block matching deduplication schemes
    m = block size in bytes
    Smd = meta data of a file in bytes
    N = number of blocks per file
    Spi = size of pivot index (a positive integer)
    Sp =  size of pivot (a positive integer)
    Sd =  size of deviation (a positive integer)
    Sgdt = size of generalized deduplication table (a positive integer)
    f = number of files
    */
    double compression_gain_gd(int m, int Smd, unsigned long long N, int Spi, int Sp,
                              int Sd, int Sgdt, int f=1) {
        double num = m + ((double) Smd / N);
        double den = Spi + Sd + ((double) Smd / N) +
                    ((double) Sgdt / (f*N))*(Spi + Sp);
        return num/den;
    }
  }
}
