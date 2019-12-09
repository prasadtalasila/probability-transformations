#!/bin/bash

echo -e "Processing the logs of Uniform Distribution..."
#create necessary directories
mkdir -p data/uniform images/uniform

#produce data for CG and dedup table plots
gawk -f scripts/uniform/classic.gawk logs/uniform_classic_dedup.log
gawk -f scripts/uniform/gr.gawk logs/uniform_GR_Dedup.log

cp data/uniform/classic_p_3.csv data/uniform/p_3.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_3.csv >> data/uniform/p_3.csv

cp data/uniform/classic_p_5.csv data/uniform/p_5.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_5.csv >> data/uniform/p_5.csv

#produce data for pdf plots
gawk -v filename=data/uniform/pdf_classic.csv -v DedupType='CD' \
  -f scripts/uniform/pdf.gawk logs/uniform_classic_pdf.log

gawk -v filename=data/uniform/pdf_gr.csv -v DedupType='GD with GR' \
  -f scripts/uniform/pdf.gawk logs/uniform_GR_pdf.log

#produce data for dedup table vs distribution parameters plot
gawk -v DedupType='CD' -v filename=data/uniform/dedup_table_variations_classic.csv \
     -f scripts/uniform/dedup_table.gawk logs/uniform_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/uniform/dedup_table_variations_gr.csv \
     -f scripts/uniform/dedup_table.gawk logs/uniform_GR_Dedup.log


#R plots
cp scripts/R/uniform/config.txt images/uniform/
#CG and dedup table plots
cp data/uniform/p_3.csv data/uniform/gain_table.csv
gawk 'NR > 1 { print $0}' data/uniform/p_5.csv >> data/uniform/gain_table.csv
Rscript scripts/R/uniform/gain_table_size_plots.R

#CG and dedup table ribbon plots
cp data/uniform/gain_table_classic.csv data/uniform/gain_table_ribbon.csv
gawk 'NR > 1 { print $0}' data/uniform/gain_table_gr.csv >> data/uniform/gain_table_ribbon.csv
Rscript scripts/R/uniform/gain_table_size_ribbon.R

#pdf plot
Rscript scripts/R/uniform/pdf_ideal.R
cp data/uniform/pdf_classic.csv data/uniform/pdf.csv
gawk 'NR > 1 { print $0}' data/uniform/pdf_gr.csv >> data/uniform/pdf.csv
Rscript scripts/R/uniform/pdf_plot.R

#dedup table vs distribution parameters plot
cp data/uniform/dedup_table_variations_classic.csv data/uniform/dedup_table_variations.csv
gawk 'NR > 1 { print $0}' data/uniform/dedup_table_variations_gr.csv >> data/uniform/dedup_table_variations.csv
Rscript scripts/R/uniform/dedup_table_variations.R

echo -e "\n"
