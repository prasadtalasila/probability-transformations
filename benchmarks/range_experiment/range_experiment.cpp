#include "range_experiment.hpp"

range_experiment::range_experiment(
  unsigned int threads, unsigned long long int Nblocks,
  unsigned int Nincrement) : threads(threads), Nblocks(Nblocks),
  Nincrement(Nincrement) {
  max_steps = Nblocks / (threads*Nincrement);
}

void range_experiment::binomial_dist() {
  range_experiment::binomial_dist(std::pow(10,3),
    "binomial_dist,N=10^3 and p=0.5");
  range_experiment::binomial_dist(std::pow(10,5),
    "binomial_dist,N=10^5 and p=0.5");
}

void range_experiment::const_dist() {
  std::list<pt::generators::std::const_distribution> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::const_distribution(1));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment("const_dist,number=1");
  delete range_experiment_ptr;
}

void range_experiment::geom_dist() {
  geom_dist(std::pow(10,-3), "geom_dist,p=10^-3");
  geom_dist(std::pow(10,-5), "geom_dist,p=10^-5");
}

void range_experiment::increment_dist() {
  std::list<pt::generators::std::increment_distribution> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::increment_distribution(i));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment("increment_dist,increment=1 to 10");
  delete range_experiment_ptr;
}

void range_experiment::poisson_dist() {
  poisson_dist(1, "poisson_dist,lambda=1");
  poisson_dist(10, "poisson_dist,lambda=10");
}

void range_experiment::uniform_dist() {
  uniform_dist(std::pow(10,3), "uniform_dist,p=10^-3");
  uniform_dist(std::pow(10,5), "uniform_dist,p=10^-5");
}

void range_experiment::run_all() {
  binomial_dist();
  const_dist();
  geom_dist();
  poisson_dist();
  uniform_dist();
  increment_dist();
}


//private methods

void range_experiment::binomial_dist(unsigned int N, std::string s) {
  std::list<pt::generators::std::BinomialDist> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::BinomialDist(i, N, 0.5));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment(s);
  delete range_experiment_ptr;
}

void range_experiment::geom_dist(double p, std::string s) {
  std::list<pt::generators::std::GeometricDist> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::GeometricDist(i, p));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment(s);
  delete range_experiment_ptr;
}

void range_experiment::poisson_dist(unsigned int lambda, std::string s) {
  std::list<pt::generators::std::PoissonDist> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::PoissonDist(i, lambda));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment(s);
  delete range_experiment_ptr;
}

unsigned int range_experiment::run() {
  pt::dedup::Table merged_table;
  for (unsigned long long int steps = 1; steps <= max_steps; steps++) {
    range_experiment_ptr->run(Nincrement);
    std::tie(merged_table, std::ignore) = range_experiment_ptr->
      merge_tables(merged_table);
  }
  return merged_table.entries();
}

void range_experiment::time_experiment(std::string dist_name) {
  auto start = std::chrono::high_resolution_clock::now();
  auto table_size = run();
  auto end = std::chrono::high_resolution_clock::now();
  auto time_taken = std::chrono::duration_cast<
    std::chrono::seconds>(end - start);

  std::cout << dist_name << "," << threads << "," << Nincrement << ","
    << Nblocks << "," << table_size << "," << time_taken.count() << std::endl;
}

void range_experiment::uniform_dist(unsigned long int max, std::string s) {
  std::list<pt::generators::std::UniformDist> dist_list ;
  for (unsigned int i = 1; i <= threads; i++) {
    dist_list.push_back(pt::generators::std::UniformDist(i, 0, max));
  }
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
    gen(dist_list.begin(), dist_list.end());

  range_experiment_ptr = new pt::experiments::range_experiment {gen};
  time_experiment(s);
  delete range_experiment_ptr;
}
