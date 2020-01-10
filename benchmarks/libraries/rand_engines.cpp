#include <random>
#include <cmath>

void mt19937(unsigned int a) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

void mt19937_64(unsigned int a) {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

void randlux48(unsigned int a) {
    std::random_device rd;
    std::ranlux48 gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

void randlux24(unsigned int a) {
    std::random_device rd3;
    std::ranlux24 gen3(rd3());
    std::binomial_distribution<> d3(1000, 0.5);
    for (int n = 0; n < std::pow(10,7); ++n)
        d3(gen3);
}

void randlux48_base(unsigned int a) {
    std::random_device rd;
    std::ranlux48_base gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

void randlux24_base(unsigned int a) {
    std::random_device rd3;
    std::ranlux24_base gen3(rd3());
    std::binomial_distribution<> d3(1000, 0.5);
    for (int n = 0; n < std::pow(10,7); ++n)
        d3(gen3);
}

void minstd_rand(unsigned int a) {
    std::random_device rd;
    std::minstd_rand gen(rd());
    std::binomial_distribution<> d(1000, 0.5);
    for (int n = 0; n < std::pow(10,a); ++n)
        d(gen);
}

int main()
{
  unsigned int a = 7;
  mt19937(a);
  mt19937_64(a);
  randlux48(a);
  randlux24(a);
  randlux48_base(a);
  randlux24_base(a);
  minstd_rand(a);
}

//speed rankings:
//mt19937_64 ~ mt19937 ~ minstd_rand ~ randlux48_base << randlux48 <<<< randlux24_base << randlux24
