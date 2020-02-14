#/bin/bash
# script to generate the generation sizes
# needs to be run from top-level directory of the repository

#generation size for classic deduplication
mkdir -p paper_results/logs/gen_size/classic
nohup ./build/paper_results/gen_size/classic/driver \
 >paper_results/logs/nohup/gen_size_classic.out 2>&1 &

#generation size for generalized deduplication
mkdir -p paper_results/logs/gen_size/gr
nohup ./build/paper_results/gen_size/gr/driver \
 >paper_results/logs/nohup/gen_size_classic.out 2>&1 &
