#/bin/bash
# script to generate the generation sizes
# needs to be run from top-level directory of the repository

#generation size for classic deduplication
mkdir -p paper_result/log/gen_size/classic
nohup ./build/paper_result/gen_size/classic/driver \
 >paper_result/log/nohup/gen_size_classic.out 2>&1 &

#generation size for generalized deduplication
mkdir -p paper_result/log/gen_size/gr
nohup ./build/paper_result/gen_size/gr/driver \
 >paper_result/log/nohup/gen_size_classic.out 2>&1 &
