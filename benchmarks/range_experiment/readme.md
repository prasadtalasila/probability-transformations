#### Concurrent performance of range_experiment class

**range_experiment** class (src/pt/experiments/range_experiment.cpp) has multi-threading capabilities embedded in it. The benefits of this concurrency in `range_experiment` class are as follows.    

* Ability to complete deduplication analysis faster. This analysis is independent of the sources of deduplication data. The source generators can be standard C++ library generators, block generators or files on disk.
* Ability to concurrently process many files on a system to estimate gains of generalized deduplication.
* Ability to create hierarchical deduplication infrastructure inside a single server. This is useful for scalable IoT systems.

The execution times with and without the multi-threaded enhancements are as follows:

| dist_name | distribution parameters | threads | Nincrement | Nblocks | deduplication table size | time_taken(sec) |
| --------- | ---- | ---- | ---- | ---- | ---- | ---- |
| binomial | N=10^3 and p=0.5 | 1 | N/A | 10^8 | 174 | 98 |
| binomial | N=10^3 and p=0.5 | 10 | 10^4 | 10^8 | 176 | 16 |
| binomial | N=10^5 and p=0.5 | 1 | N/A | 10^8 | 1,601 | 136 |
| binomial | N=10^5 and p=0.5 | 10 | 10000 | 10^8 | 1,611 | 40 |
| constant | constant=1 | 1 | N/A | 10^8 | 1 | 8 |
| constant | constant=1 | 10 | 10^4 | 10^8 | 1 | 1 |
| geometric |  p=10^-3 | 1 | N/A | 10^8 | 12,111 | 443 |
| geometric | p=10^-3 | 10 | 10^4 | 10^8 | 12,062 | 222 |
| geometric | p=10^-5 | 1 | N/A | 10^8 | 747,949 | 41,824 |
| geometric | p=10^-5 | 10 | 10^4 | 10^8 | 748,332 | 19,403 |
| poisson | lambda=1 | 1 | N/A | 10^8 | 11 | 35 |
| poisson | lambda=1 | 10 | 10^4 | 10^8 | 12 | 4 |
| poisson | lambda=10 | 1 | N/A | 10^8 | 34 | 126 |
| poisson | lambda=10 | 10 | 10^4 | 10^8 | 33 | 14 |
| uniform | p=10^-3 | 1 | N/A | 10^8 | 1,001 | 57 |
| uniform | p=10^-3 | 10 | 10^4 | 10^8 | 1,001 | 19 |
| uniform | p=10^-5 | 1 | N/A | 10^8 | 100,001 | 4,001 |
| uniform | p=10^-5 | 10 | 10^4 | 10^8 | 100,001 | 1,900 |


#### Some Observations
* Using large N for binomial distribution slows down the generation of values from binomial generator.
* Similarly, using max value for uniform distribution slows down the generation of values for uniform distribution.
* For geometric and poisson distributions, the value generation times
don't get impacted much by the chosen values.
* Increasing the synchronization interval (large Nincrements) for range_experiment reduces the execution time.
* Among the distributions, the worst case is that of incremental distribution. The compression gain for an incremental distribution in the case of classic deduplication monotonically decreases with increasing N.
