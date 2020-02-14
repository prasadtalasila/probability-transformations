#!/bin/bash

# commands to produce the logs of classic and generalized deduplication
# the results of the experiments are stored in "paper_results/logs"
# directory.
# terminal output from the background jobs is stored in nohup directory.
mkdir -p paper_results/logs/nohup
nohup ./build/paper_results/deduplication/classic/classic_driver \
  >paper_results/logs/nohup/dedup_classic_driver.out 2>&1 &

nohup ./build/paper_results/deduplication/gr/gr_driver \
  >paper_results/logs/nohup/dedup_gr_driver.out 2>&1 &

# run the experiments for producing the generation sizes
bash scripts/gen_size.sh
