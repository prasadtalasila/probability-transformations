#!/bin/bash

#create necessary directories
mkdir -p data/binomial images/binomial

#process logs from binomial distribution to produce CG and dedup table plots
gawk -f scripts/binomial/classic.gawk logs/binomial_classic_dedup.log
gawk -f scripts/binomial/gr.gawk logs/binomial_GR_Dedup.log

cp data/binomial/classic_N_100000.csv data/binomial/N_100000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_100000.csv >> data/binomial/N_100000.csv

cp data/binomial/classic_N_1000.csv data/binomial/N_1000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_1000.csv >> data/binomial/N_1000.csv


#process logs from binomial distribution to produce pdf plots
gawk -v filename=data/binomial/pdf_classic.csv -v DedupType='CD' \
     -f scripts/binomial/pdf.gawk logs/binomial_classic_pdf.log
gawk -v filename=data/binomial/pdf_gr.csv -v DedupType='GD with GR' \
     -f scripts/binomial/pdf.gawk logs/binomial_GR_pdf.log


#produce dedup table vs distribution parameters plot
gawk -v DedupType='CD' -v filename=data/binomial/dedup_table_variations_classic.csv \
     -f scripts/binomial/dedup_table.gawk logs/binomial_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/binomial/dedup_table_variations_gr.csv \
     -f scripts/binomial/dedup_table.gawk logs/binomial_GR_Dedup.log


#combine data to create "binomial" plots
cp scripts/R/binomial/config.txt images/binomial/
cp data/binomial/N_100000.csv data/binomial/gain_table.csv
gawk 'NR > 1 { print $0}' data/binomial/N_1000.csv >> data/binomial/gain_table.csv
Rscript scripts/R/binomial/gain_table_size_plots.R

cp data/binomial/pdf_classic.csv data/binomial/pdf.csv
gawk 'NR > 1 { print $0}' data/binomial/pdf_gr.csv >> data/binomial/pdf.csv
Rscript scripts/R/binomial/pdf_plot.R

cp data/binomial/dedup_table_variations_classic.csv data/binomial/dedup_table_variations.csv
gawk 'NR > 1 { print $0}' data/binomial/dedup_table_variations_gr.csv >> data/binomial/dedup_table_variations.csv
Rscript scripts/R/binomial/dedup_table_variations.R
