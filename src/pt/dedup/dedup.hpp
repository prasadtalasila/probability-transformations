#pragma once

#include <map>

namespace pt {
  namespace dedup {
    class Table {
    public:
      Table();
      unsigned int entries();
      unsigned int insert(unsigned int block);
      void clear();
    private:
      std::map<unsigned int, unsigned int> deduptable;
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
    float compression_gain(int m, int Smd, int N, int Si, int Sdt, int f=1) {
        float num = m + ((float) Smd / N);
        float den = Si + ((float) Smd / N) + ((float) Sdt / (f*N))*(Si + m);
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
    float compression_gain_gd(int m, int Smd, int N, int Spi, int Sp,
                              int Sd, int Sgdt, int f=1) {
        float num = m + ((float) Smd / N);
        float den = Spi + Sd + ((float) Smd / N) +
                    ((float) Sgdt / (f*N))*(Spi + Sp);
        return num/den;
    }
  }
}
