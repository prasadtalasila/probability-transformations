#!/bin/bash

# commands to produce the logs of classic and generalized deduplication
# the results of the experiments are stored in "paper_results/logs"
# directory.
# terminal output from the background jobs is stored in nohup directory.
mkdir -p paper_results/logs/nohup
nohup ./build/paper_results/deduplication/classic/binomial/binomialDedup \
  >paper_results/logs/nohup/binomialDedup.out 2>&1 &
nohup ./build/paper_results/deduplication/classic/geom/geomDedup \
  >paper_results/logs/nohup/geomDedup.out 2>&1 &
nohup ./build/paper_results/deduplication/classic/poisson/poissonDedup \
  >paper_results/logs/nohup/poissonDedup.out 2>&1 &
nohup ./build/paper_results/deduplication/classic/uniform/uniformDedup \
  >paper_results/logs/nohup/uniformDedup.out 2>&1 &
nohup ./build/paper_results/deduplication/gr/binomial/binomial_GR_Dedup \
  >paper_results/logs/nohup/binomial_GR.out 2>&1 &
nohup ./build/paper_results/deduplication/gr/geom/geom_GR_Dedup \
  >paper_results/logs/nohup/geom_GR.out 2>&1 &
nohup ./build/paper_results/deduplication/gr/poisson/poisson_GR_Dedup \
  >paper_results/logs/nohup/poisson_GR.out 2>&1 &
nohup ./build/paper_results/deduplication/gr/uniform/uniform_GR_Dedup \
  >paper_results/logs/nohup/uniform_GR.out 2>&1 &

# run the experiments for producing the generation sizes
bash scripts/gen_size.sh
