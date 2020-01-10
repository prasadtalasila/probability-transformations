#include <cmath>
#include <functional>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

void mt19937(const unsigned int a) {
    std::mt19937 gen(std::hash<std::thread::id>()(std::this_thread::get_id()));
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

void sequential(const unsigned int a) {
  mt19937(a);
  mt19937(a);
  mt19937(a);
}

void concurrent(const unsigned int a) {
  std::vector<std::thread> thread_vec;

  thread_vec.emplace_back(std::thread(mt19937, a));
  thread_vec.emplace_back(std::thread(mt19937, a));
  thread_vec.emplace_back(std::thread(mt19937, a));

  for(auto& t : thread_vec)
    t.join();
}

int main() {
  unsigned int a = 7;
  sequential(a);
  concurrent(a);
}

