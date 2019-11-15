#!/bin/bash

#create necessary directories
mkdir -p data/poisson images/poisson

#process logs from poisson distribution
gawk -f scripts/poisson/classic.gawk logs/poisson_classic_dedup.log
gawk -f scripts/poisson/gr.gawk logs/poisson_GR_Dedup.log

cp data/poisson/classic.csv data/poisson/1.csv
gawk 'NR > 1 { print $0}' data/poisson/gr.csv >> data/poisson/1.csv

#combine data to create "poisson" plots
cp scripts/R/poisson/config.txt images/poisson/
cp data/poisson/1.csv data/poisson/gain_table.csv
Rscript scripts/R/poisson/gain_table_size_plots.R

