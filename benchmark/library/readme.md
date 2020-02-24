### Random number generation

For a review of random number library, see [random](https://en.cppreference.com/w/cpp/numeric/random).    

The random number generators available in C++ standard library have the following relative execution speeds.    
`mt19937_64 ~ mt19937 ~ minstd_rand ~ randlux48_base << randlux48 <<<< randlux24_base << randlux24`

To know the precise numbers, execute the following commands:    
```
clang++ -fno-omit-frame-pointer -o rand_engines rand_engines.cpp
sudo perf record -o rand_engines.data -g ./rand_engines
sudo perf report -i rand_engines.data
```
You can look at the execution speeds of different random number generators by looking at the percentage of execution time taken by different random number generators.

The results from one sample run of the `rand_engines` executable are as follows:

| Rand Engine        | % of Execution Time |    
| ------------- |:-------------:|    
| randlux48     | 39% |    
| randlux24     | 21% |    
| randlux24_base | 7% |    
| minstd_rand   | 7% |
| mt19937       | 6.5% |
| randlux48_base | 6.5% |
| mt19937_64    | 6% |

----
### Concurrent Execution of Random Number Generators

Concurrent execution of random number generators definitely help. We can get to that conclusion by running the following programs.

You can come to the same conclusion by running the following commands.    
```
clang++ -o seq_rand_speed seq_rand_speed.cpp
time ./seq_rand_speed
#real	0m24.241s
#user	0m24.239s
#sys	0m0.000s

clang++ -lpthread -o con_rand_speed con_rand_speed.cpp
time ./con_rand_speed
#real	0m10.305s
#user	0m28.707s
#sys	0m0.008s
```
Both the programs run `mt19937` generator three times. Sequential program runs the generator sequentially and the concurrent program runs the three instances of `mt19937` generator in three threads.    
We can see that the concurrent program runs in 10 seconds while the sequential program runs in 24 seconds.    
The `rand_speed.cpp` combines both the sequential and concurrent runs of the generators to be used for performance profiling.

----
