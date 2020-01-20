#/bin/bash
# script to generate the generation sizes
# needs to be run from top-level directory of the repository

nohup ./build/paper_results/gen_size/classic/binomial >./paper_results/logs/binomial.out 2>&1 &
nohup ./build/paper_results/gen_size/classic/geom >./paper_results/logs/geom.out 2>&1 &
nohup ./build/paper_results/gen_size/classic/poisson >./paper_results/logs/poisson.out 2>&1 &
nohup ./build/paper_results/gen_size/classic/uniform >./paper_results/logs/uniform.out 2>&1 &
