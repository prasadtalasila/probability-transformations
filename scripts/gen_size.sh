#/bin/bash
# script to generate the generation sizes
# needs to be run from top-level directory of the repository

#generation size for classic deduplication
mkdir -p paper_results/logs/gen_size/classic
nohup ./build/paper_results/gen_size/classic/driver &

#generation size for generalized deduplication
mkdir -p paper_results/logs/gen_size/gr
nohup ./build/paper_results/gen_size/gr/driver &
