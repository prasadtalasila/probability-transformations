#pragma once

/*
Common symbols used for the functions are:
m = block size in bytes
Smd = meta data of a file in bytes
N = number of blocks per file
Si = size of index (a positive integer)
Sdt = size of deduplication table (a positive integer)
f = number of files
CG = compression gain of classic deduplication

Spi = size of pivot index (a positive integer)
Sp =  size of pivot (a positive integer)
Sd =  size of deviation (a positive integer)
Sgdt = size of generalized deduplication table (a positive integer)
CGgd = compression gain of generalized deduplication

gd suffix = functions to be used for generalized deduplication
*/

namespace pt {
  namespace experiments {
    namespace calculators {
      //Compression gain of the classic block matching deduplication schemes
      double compression_gain(int m, int Smd, unsigned long long N, int Si,
        int Sdt, int f=1) {
        double num = m + ((double) Smd / N);
        float den = Si + ((double) Smd / N) + ((double) Sdt / (f*N))*(Si + m);
        return num/den;
      }

      //Compression gain of the generalized block matching deduplication schemes
      double compression_gain_gd(int m, int Smd, unsigned long long N, int Spi,
        int Sp, int Sd, int Sgdt, int f=1) {
        double num = m + ((double) Smd / N);
        double den = Spi + Sd + ((double) Smd / N) +
          ((double) Sgdt / (f*N))*(Spi + Sp);
        return num/den;
      }

      //deduplication table size of the classic block matching
      //deduplication schemes for a given compression gain
      int table_size(int m, int Smd, unsigned long long N, int Si,
        double CG, int f=1) {
        double multiplier1 = ((double) (f*N)/(Si + m));
        double multiplier2 = ((double) ((m + Smd/N)/CG) - (Smd/N) - Si);
        int Sdt = (int) (multiplier1 * multiplier2);
        return Sdt;
      }

      //deduplication table size of the generalized block matching deduplication
      //schemes for a given compression gain
      unsigned int table_size_gd(int m, int Smd, unsigned long long int N, 
        int Spi, int Sp, int Sd, double CGgd, int f=1) {
        double multiplier1 = ((double) (f*N)/(Spi + Sp));
        double multiplier2 = ((double) ((m + Smd/N)/CGgd) - (Smd/N) - Spi - Sd);
        unsigned int Sgdt = (unsigned int) (multiplier1 * multiplier2);
        return Sgdt;
      }
    }
  }
}
