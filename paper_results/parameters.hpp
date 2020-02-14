#ifndef PARAMETERS
 #define PARAMETERS

#include <cmath>
#include <tuple>
#include <vector>

/*
This file contains the relevant parameters of all the probability
distributions. In order to generate different results,
all you have to do is change the respective distribution
parameters here and then build the project.
*/

namespace paper_results {
  std::vector<std::pair<unsigned int, float> > binomial_parameters();
  std::vector<float> geom_parameters();
  std::vector<unsigned int> poisson_parameters();
  std::vector<unsigned int> uniform_parameters();
  std::vector<unsigned long long int> Nblocks_vector();

  //directory to store the log files
  const std::string dir_path = "./paper_results/logs/";

  const unsigned int trials = 5;
  /*
  Nblocks_limit = maximum number of Nblocks to run the
    experiments
  max_Nincrement = maximum limit on Nincrement for incremental
    experiments; the Nincrement helps set the synchronization
    point for concurrent experiments. This value acts as
    a trade off between synchronization cost vs
    memory consumption by common elements in deduplication tables
    of concurrent experiments.
  Nincrement_seq_limit = maximum Nincrement below which only
    one thread is run (i.e, no concurrency).

  These three parameters must be powers of 10
  */
  const unsigned long long int Nblocks_limit = std::pow(10,2);
  const unsigned long long int max_Nincrement = std::pow(10,4);
  const unsigned long long int Nincrement_seq_limit = std::pow(10,3);

  // increase to a larger number only on servers with
  //more than twenty virtual processors
  const unsigned int threads = 10;
  const unsigned int max_pdf_entries = 500;

  //distribution-specific limits
  const unsigned long long int binomial_maxN = std::pow(10,2);
  const float geom_minP = std::pow(10,-2);
  const unsigned int max_lambda = std::pow(10,2);
  //min(Nblocks_limit, max_limit) given below will be taken as
  //the max_limit
  const unsigned int max_limit = std::pow(10,3);

  //experiment parameters
  /*
  Common parameters
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Nblocks = number of blocks per file
  f = number of files
  Sdt = size of deduplication table (a positive integer)
  CGd = compression gain of the classic deduplication

  //parameters specific to generalized deduplication
  Spi = size of pivot index (a positive integer)
  Sp =  size of pivot (a positive integer)
  Sd =  size of deviation (a positive integer)
  */
  const int m = 1024;
  const int Smd = 40;
  const int Si = 2;
  const int f=1;

  const int Spi = 2;
  const int Sp = 1022;
  const int Sd = 1;

  /*
  gr_k = number of bytes to be used for k of golomb rice.
    1 <= k << m where m is the block size.
  */
  const unsigned int gr_k = 1;
}

#endif
