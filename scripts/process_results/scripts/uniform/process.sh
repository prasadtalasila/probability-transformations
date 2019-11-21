#!/bin/bash

echo -e "Processing the logs of Binomial Distribution..."
#create necessary directories
mkdir -p data/uniform images/uniform

#process logs from uniform distribution
gawk -f scripts/uniform/classic.gawk logs/uniform_classic_dedup.log
gawk -f scripts/uniform/gr.gawk logs/uniform_GR_Dedup.log

cp data/uniform/classic_p_3.csv data/uniform/p_3.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_3.csv >> data/uniform/p_3.csv

cp data/uniform/classic_p_5.csv data/uniform/p_5.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_5.csv >> data/uniform/p_5.csv

gawk -v filename=data/uniform/pdf_classic.csv -v DedupType='CD' \
  -f scripts/uniform/pdf.gawk logs/uniform_classic_pdf.log

gawk -v filename=data/uniform/pdf_gr.csv -v DedupType='GD with GR' \
  -f scripts/uniform/pdf.gawk logs/uniform_GR_pdf.log

#combine data to create "uniform" plots
cp scripts/R/uniform/config.txt images/uniform/
cp data/uniform/p_3.csv data/uniform/gain_table.csv
gawk 'NR > 1 { print $0}' data/uniform/p_5.csv >> data/uniform/gain_table.csv
Rscript scripts/R/uniform/gain_table_size_plots.R

cp data/uniform/pdf_classic.csv data/uniform/pdf.csv
gawk 'NR > 1 { print $0}' data/uniform/pdf_gr.csv >> data/uniform/pdf.csv
Rscript scripts/R/uniform/pdf_plot.R

echo -e "\n"
