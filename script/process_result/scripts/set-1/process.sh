#!/bin/bash

echo -e "Processing the logs of Four distributions to create combined plots..."
#create necessary directories
mkdir -p data/set-1 images/set-1

#combine data to create "set-1" plots
cp scripts/R/set-1/config.txt images/set-1/
cp data/binomial/N_100000.csv data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/geom/p_5.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/poisson/1.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/uniform/p_5.csv >> data/set-1/data.csv
Rscript scripts/R/set-1/gain_table_size_plots.R

echo -e "\n"
