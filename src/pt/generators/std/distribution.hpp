#ifndef STD_DISTRIBUTION
 #define STD_DISTRIBUTION

#include <random>

namespace pt {
  namespace generators {
    namespace std {
      class distribution {
      public:
        virtual ~distribution() {}
        virtual void reset() = 0;
        virtual unsigned int operator()() = 0;
        virtual unsigned int operator()(unsigned int steps) = 0;
      };

      class binomial_dist : public distribution {
      public:
        //seed for MT64 generator and min,max are the range of numbers for binomial distribution
        binomial_dist(unsigned int seed, unsigned int N, float prob);
        virtual ~binomial_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::binomial_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int N;
        float prob;
        ::std::mt19937_64 gen;
        ::std::binomial_distribution<> binomial;
      };

      class const_dist : public distribution {
      public:
        const_dist(unsigned int seed);
        virtual ~const_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::const_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
      };

      class geometric_dist : public distribution {
      public:
        //seed for MT64 generator and prob is the probability for geometric distribution
        geometric_dist(unsigned int seed, float prob);
        virtual ~geometric_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::geometric_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        float prob;
        ::std::mt19937_64 gen;
        ::std::geometric_distribution<> gd;
      };

      class increment_dist : public distribution {
      public:
        increment_dist(unsigned int seed, unsigned int increment = 1);
        virtual ~increment_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::increment_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int increment;
        unsigned int current_value;
      };

      class log_dist : public distribution {
      public:
        log_dist(unsigned int base);
        virtual ~log_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::log_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int power = 0;
        unsigned int base;
        unsigned long long int multiplier = 1;
      };

      class poisson_dist : public distribution {
      public:
        //seed for MT64 generator and prob is the probability for poisson distribution
        poisson_dist(unsigned int seed, unsigned int lambda);
        virtual ~poisson_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::poisson_dist &other);
        virtual unsigned int operator()() override;
        virtual unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int lambda;
        ::std::mt19937_64 gen;
        ::std::poisson_distribution<> poisson;
      };

      class uniform_dist : public distribution {
      public:
        //seed for MT64 generator and min,max are the range of numbers for uniform distribution
        uniform_dist(unsigned int seed, unsigned int min, unsigned int max);
        virtual ~uniform_dist();
        virtual void reset() override;
        bool operator==(pt::generators::std::uniform_dist &other);
        virtual unsigned int operator()() override;
        unsigned int operator()(unsigned int steps) override;
      private:
        unsigned int seed;
        unsigned int min;
        unsigned int max;
        ::std::mt19937_64 gen;
        ::std::uniform_int_distribution<> uniform;
      };
    }
  }
}

#endif
