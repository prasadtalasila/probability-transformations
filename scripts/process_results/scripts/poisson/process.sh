#!/bin/bash

echo -e "Processing the logs of Poisson Distribution..."
#create necessary directories
mkdir -p data/poisson images/poisson

#process logs from poisson distribution
gawk -f scripts/poisson/classic.gawk logs/poisson_classic_dedup.log
gawk -f scripts/poisson/gr.gawk logs/poisson_GR_Dedup.log

cp data/poisson/classic.csv data/poisson/1.csv
gawk 'NR > 1 { print $0}' data/poisson/gr.csv >> data/poisson/1.csv

gawk -v filename=data/poisson/pdf_classic.csv -v DedupType='CD' \
  -f scripts/poisson/pdf.gawk logs/poisson_classic_pdf.log
gawk -v filename=data/poisson/pdf_gr.csv -v DedupType='GD with GR' \
  -f scripts/poisson/pdf.gawk logs/poisson_GR_pdf.log

#combine data to create "poisson" plots
cp scripts/R/poisson/config.txt images/poisson/
cp data/poisson/1.csv data/poisson/gain_table.csv
Rscript scripts/R/poisson/gain_table_size_plots.R

cp data/poisson/pdf_classic.csv data/poisson/pdf.csv
gawk 'NR > 1 { print $0}' data/poisson/pdf_gr.csv >> data/poisson/pdf.csv
Rscript scripts/R/poisson/pdf_plot.R

echo -e "\n"
