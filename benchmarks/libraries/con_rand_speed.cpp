#include <cmath>
#include <functional>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

void mt19937(const unsigned int a) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

int main() {
  std::vector<std::thread> thread_vec;
  unsigned int a = 7;

  thread_vec.emplace_back(std::thread(mt19937, a));
  thread_vec.emplace_back(std::thread(mt19937, a));
  thread_vec.emplace_back(std::thread(mt19937, a));

  for(auto& t : thread_vec)
    t.join();
}
