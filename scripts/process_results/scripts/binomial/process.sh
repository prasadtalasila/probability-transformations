#!/bin/bash

#create necessary directories
mkdir -p data/binomial images/binomial

#process logs from binomial distribution
gawk -f scripts/binomial/classic.gawk logs/binomial_classic_dedup.log
gawk -f scripts/binomial/gr.gawk logs/binomial_GR_Dedup.log

cp data/binomial/classic_N_100000.csv data/binomial/N_100000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_100000.csv >> data/binomial/N_100000.csv

cp data/binomial/classic_N_1000.csv data/binomial/N_1000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_1000.csv >> data/binomial/N_1000.csv


#combine data to create "binomial" plots
cp scripts/R/binomial/config.txt images/binomial/
cp data/binomial/N_100000.csv data/binomial/gain_table.csv
gawk 'NR > 1 { print $0}' data/binomial/N_1000.csv >> data/binomial/gain_table.csv
Rscript scripts/R/binomial/gain_table_size_plots.R

