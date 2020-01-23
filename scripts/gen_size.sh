#/bin/bash
# script to generate the generation sizes
# needs to be run from top-level directory of the repository

#generation size for classic deduplication
mkdir -p paper_results/logs/gen_size/classic
nohup ./build/paper_results/gen_size/classic/binomial \
  >./paper_results/logs/gen_size/classic/binomial.out 2>&1 &

nohup ./build/paper_results/gen_size/classic/geom \
  >./paper_results/logs/gen_size/classic/geom.out 2>&1 &

nohup ./build/paper_results/gen_size/classic/poisson \
  >./paper_results/logs/gen_size/classic/poisson.out 2>&1 &

nohup ./build/paper_results/gen_size/classic/uniform \
  >./paper_results/logs/gen_size/classic/uniform.out 2>&1 &

#generation size for generalized deduplication
mkdir -p paper_results/logs/gen_size/gr
nohup ./build/paper_results/gen_size/gr/binomial \
  >./paper_results/logs/gen_size/gr/binomial.out 2>&1 &

nohup ./build/paper_results/gen_size/gr/geom \
  >./paper_results/logs/gen_size/gr/geom.out 2>&1 &

nohup ./build/paper_results/gen_size/gr/poisson \
  >./paper_results/logs/gen_size/gr/poisson.out 2>&1 &

nohup ./build/paper_results/gen_size/gr/uniform \
  >./paper_results/logs/gen_size/gr/uniform.out 2>&1 &
