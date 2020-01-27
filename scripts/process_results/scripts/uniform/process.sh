#!/bin/bash

echo -e "Processing the logs of Uniform Distribution..."
#create necessary directories
mkdir -p data/uniform images/uniform

echo -e ">>>Producing data for CG and dedup table plots..."
gawk -f scripts/uniform/classic.gawk logs/uniform_classic_dedup.log
gawk -f scripts/uniform/gr.gawk logs/uniform_GR_Dedup.log

cp data/uniform/classic_p_3.csv data/uniform/p_3.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_3.csv >> data/uniform/p_3.csv

cp data/uniform/classic_p_5.csv data/uniform/p_5.csv
gawk 'NR > 1 { print $0}' data/uniform/gr_p_5.csv >> data/uniform/p_5.csv

echo -e ">>>Producing data for pdf plot..."
gawk -v filename=data/uniform/pdf_classic.csv -v DedupType='CD' \
  -f scripts/uniform/pdf.gawk logs/uniform_classic_pdf.log

gawk -v filename=data/uniform/pdf_gr.csv -v DedupType='GD with GR' \
  -f scripts/uniform/pdf.gawk logs/uniform_GR_pdf.log

echo -e ">>>Producing data for dedup table vs distribution parameters plots..."
gawk -v DedupType='CD' -v filename=data/uniform/dedup_table_variations_classic.csv \
     -f scripts/uniform/dedup_table.gawk logs/uniform_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/uniform/dedup_table_variations_gr.csv \
     -f scripts/uniform/dedup_table.gawk logs/uniform_GR_Dedup.log


echo -e ">>>Producing data for generation size plot..."
gawk -v DedupType='CD' -v header="true" -v filename=data/gen_size/uniform -f scripts/uniform/gen_size.gawk logs/gen_size/classic/uniform.out
gawk -v DedupType='GD with GR' -v header="false" -v filename=data/gen_size/uniform -f scripts/uniform/gen_size.gawk logs/gen_size/gr/uniform.out


echo -e ">>>Starting the generation of R plots..."
cp scripts/R/uniform/config.txt images/uniform/
echo -e ">>>Producing CG and deduptable plots..."
cp data/uniform/p_3.csv data/uniform/gain_table.csv
gawk 'NR > 1 { print $0}' data/uniform/p_5.csv >> data/uniform/gain_table.csv
Rscript scripts/R/uniform/gain_table_size_plots.R

echo -e ">>>Producing CG and deduptable range plots..."
cp data/uniform/gain_table_classic.csv data/uniform/gain_table_ribbon.csv
gawk 'NR > 1 { print $0}' data/uniform/gain_table_gr.csv >> data/uniform/gain_table_ribbon.csv
Rscript scripts/R/uniform/gain_table_size_ribbon.R

echo -e ">>>Producing pdf plots..."
Rscript scripts/R/uniform/pdf_ideal.R
cp data/uniform/pdf_classic.csv data/uniform/pdf.csv
gawk 'NR > 1 { print $0}' data/uniform/pdf_gr.csv >> data/uniform/pdf.csv
Rscript scripts/R/uniform/pdf_plot.R

echo -e ">>>Producing dedup table vs distribution parameters plots..."
cp data/uniform/dedup_table_variations_classic.csv data/uniform/dedup_table_variations.csv
gawk 'NR > 1 { print $0}' data/uniform/dedup_table_variations_gr.csv >> data/uniform/dedup_table_variations.csv
Rscript scripts/R/uniform/dedup_table_variations.R

echo -e ">>>Producing generation size vs distribution parameter (p)..."
Rscript scripts/R/uniform/gen_size.R

echo -e "\n"
