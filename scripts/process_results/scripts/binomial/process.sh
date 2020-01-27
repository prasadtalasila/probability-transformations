#!/bin/bash

echo -e ">>>Processing the logs of Binomial Distribution..."
#create necessary directories
mkdir -p data/binomial images/binomial

echo -e ">>>Producing data for CG and dedup table plots..."
gawk -f scripts/binomial/classic.gawk logs/binomial_classic_dedup.log
gawk -f scripts/binomial/gr.gawk logs/binomial_GR_Dedup.log

cp data/binomial/classic_N_100000.csv data/binomial/N_100000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_100000.csv >> data/binomial/N_100000.csv

cp data/binomial/classic_N_1000.csv data/binomial/N_1000.csv
gawk 'NR > 1 { print $0}' data/binomial/gr_N_1000.csv >> data/binomial/N_1000.csv


echo -e ">>>Producing data for pdf plot..."
gawk -v filename=data/binomial/pdf_native.csv -v DedupType='Binomial' \
     -f scripts/binomial/pdf.gawk logs/binomial_pdf.log
gawk -v filename=data/binomial/pdf_classic.csv -v DedupType='CD' \
     -f scripts/binomial/pdf.gawk logs/binomial_classic_pdf.log
gawk -v filename=data/binomial/pdf_gr.csv -v DedupType='GD with GR' \
     -f scripts/binomial/pdf.gawk logs/binomial_GR_pdf.log


echo -e ">>>Producing data for dedup table vs distribution parameters plots..."
gawk -v DedupType='CD' -v filename=data/binomial/dedup_table_variations_classic \
     -f scripts/binomial/dedup_table.gawk logs/binomial_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/binomial/dedup_table_variations_gr \
     -f scripts/binomial/dedup_table.gawk logs/binomial_GR_Dedup.log


echo -e ">>>Producing data for generation size plots..."
gawk -v DedupType='CD' -v header="true" -v filename=data/gen_size/binomial -f scripts/binomial/gen_size.gawk logs/gen_size/classic/binomial.out
gawk -v DedupType='GD with GR' -v header="false" -v filename=data/gen_size/binomial      -f scripts/binomial/gen_size.gawk logs/gen_size/gr/binomial.out


echo -e ">>>Starting the generation of R plots..."
cp scripts/R/binomial/config.txt images/binomial/
echo -e ">>>Producing CG and deduptable plots..."
cp data/binomial/N_100000.csv data/binomial/gain_table.csv
gawk 'NR > 1 { print $0}' data/binomial/N_1000.csv >> data/binomial/gain_table.csv
Rscript scripts/R/binomial/gain_table_size_plots.R

echo -e ">>>Producing CG and deduptable range plots..."
cp data/binomial/gain_table_classic.csv data/binomial/gain_table_ribbon.csv
gawk 'NR > 1 { print $0}' data/binomial/gain_table_gr.csv >> data/binomial/gain_table_ribbon.csv
Rscript scripts/R/binomial/gain_table_size_ribbon.R

echo -e ">>>Producing pdf plots..."
Rscript scripts/R/binomial/pdf_ideal.R
cp data/binomial/pdf_native.csv data/binomial/pdf.csv
gawk 'NR > 1 { print $0}' data/binomial/pdf_classic.csv >> data/binomial/pdf.csv
gawk 'NR > 1 { print $0}' data/binomial/pdf_gr.csv >> data/binomial/pdf.csv
Rscript scripts/R/binomial/pdf_plot.R

echo -e ">>>Producing dedup table vs distribution parameters plots..."
cp data/binomial/dedup_table_variations_classic_n.csv data/binomial/dedup_table_variations_n.csv
gawk 'NR > 1 { print $0}' data/binomial/dedup_table_variations_gr_n.csv >> data/binomial/dedup_table_variations_n.csv
cp data/binomial/dedup_table_variations_classic_p.csv data/binomial/dedup_table_variations_p.csv
gawk 'NR > 1 { print $0}' data/binomial/dedup_table_variations_gr_p.csv >> data/binomial/dedup_table_variations_p.csv
Rscript scripts/R/binomial/dedup_table_variations.R

echo -e ">>>Producing generation size vs distribution parameters plots..."
Rscript scripts/R/binomial/gen_size.R

echo -e "\n"
