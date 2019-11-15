#!/bin/bash

#create necessary directories
mkdir -p data/geom images/geom

#process logs from geometric distribution
cut -d "," -f 2- logs/geom_classic_dedup.log | gawk -f scripts/geom/classic.gawk
cut -d "," -f 2- logs/geom_GR_Dedup.log | gawk -f scripts/geom/gr.gawk

cp data/geom/classic_p_3.csv data/geom/p_3.csv
gawk 'NR > 1 { print $0}' data/geom/gr_p_3.csv >> data/geom/p_3.csv

cp data/geom/classic_p_5.csv data/geom/p_5.csv
gawk 'NR > 1 { print $0}' data/geom/gr_p_5.csv >> data/geom/p_5.csv

#combine data to create "geometric" plots
cp scripts/R/geom/config.txt images/geom/
cp data/geom/p_3.csv data/geom/gain_table.csv
gawk 'NR > 1 { print $0}' data/geom/p_5.csv >> data/geom/gain_table.csv
Rscript scripts/R/geom/gain_table_size_plots.R

