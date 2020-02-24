#!/bin/bash

echo -e "Processing the logs of Poisson distribution..."
#create necessary directories
mkdir -p data/poisson images/poisson

echo -e ">>>Producing data for CG and dedup table plots..."
gawk -f scripts/poisson/classic.gawk logs/poisson_classic_dedup.log
gawk -f scripts/poisson/gr.gawk logs/poisson_GR_Dedup.log

cp data/poisson/classic_1.csv data/poisson/1.csv
gawk 'NR > 1 { print $0}' data/poisson/gr_1.csv >> data/poisson/1.csv

echo -e ">>>Producing data for pdf plot..."
gawk -v filename=data/poisson/pdf_native.csv -v DedupType='Native' \
  -f scripts/poisson/pdf.gawk logs/poisson_pdf.log
gawk -v filename=data/poisson/pdf_classic.csv -v DedupType='CD' \
  -f scripts/poisson/pdf.gawk logs/poisson_classic_pdf.log
gawk -v filename=data/poisson/pdf_gr.csv -v DedupType='GD with GR' \
  -f scripts/poisson/pdf.gawk logs/poisson_GR_pdf.log

echo -e ">>>Producing data for dedup table vs distribution parameters plots..."
gawk -v DedupType='CD' -v filename=data/poisson/dedup_table_variations_classic.csv \
     -f scripts/poisson/dedup_table.gawk logs/poisson_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/poisson/dedup_table_variations_gr.csv \
     -f scripts/poisson/dedup_table.gawk logs/poisson_GR_Dedup.log

echo -e ">>>Producing data for generation size plot..."
gawk -v DedupType='CD' -v header="true" -v filename=data/gen_size/poisson -f scripts/geom/gen_size.gawk logs/gen_size/classic/poisson.out
gawk -v DedupType='GD with GR' -v header="false" -v filename=data/gen_size/poisson -f scripts/geom/gen_size.gawk logs/gen_size/gr/poisson.out


echo -e ">>>Starting the generation of R plots..."
cp scripts/R/poisson/config.txt images/poisson/
echo -e ">>>Producing CG and deduptable plots..."
cp data/poisson/classic.csv data/poisson/gain_table.csv
gawk 'NR > 1 { print $0}' data/poisson/gr.csv >> data/poisson/gain_table.csv
Rscript scripts/R/poisson/gain_table_size_plots.R

echo -e ">>>Producing CG and deduptable range plots..."
cp data/poisson/classic_ribbon.csv data/poisson/gain_table_ribbon.csv
gawk 'NR > 1 { print $0}' data/poisson/gr_ribbon.csv >> data/poisson/gain_table_ribbon.csv
Rscript scripts/R/poisson/gain_table_size_ribbon.R

echo -e ">>>Producing pdf plots..."
Rscript scripts/R/poisson/pdf_ideal.R
cp data/poisson/pdf_native.csv data/poisson/pdf.csv
gawk 'NR > 1 { print $0}' data/poisson/pdf_classic.csv >> data/poisson/pdf.csv
gawk 'NR > 1 { print $0}' data/poisson/pdf_gr.csv >> data/poisson/pdf.csv
Rscript scripts/R/poisson/pdf_plot.R

echo -e ">>>Producing dedup table vs distribution parameters plots..."
cp data/poisson/dedup_table_variations_classic.csv data/poisson/dedup_table_variations.csv
gawk 'NR > 1 { print $0}' data/poisson/dedup_table_variations_gr.csv >> data/poisson/dedup_table_variations.csv
Rscript scripts/R/poisson/dedup_table_variations.R

echo -e ">>>Producing generation size vs distribution parameter (lambda)..."
Rscript scripts/R/poisson/gen_size.R

echo -e "\n"
