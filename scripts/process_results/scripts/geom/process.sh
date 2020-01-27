#!/bin/bash

echo -e "Processing the logs of Geometric Distribution..."
#create necessary directories
mkdir -p data/geom images/geom

echo -e ">>>Producing data for CG and dedup table plots..."
cut -d "," -f 2- logs/geom_classic_dedup.log | gawk -f scripts/geom/classic.gawk
cut -d "," -f 2- logs/geom_GR_Dedup.log | gawk -f scripts/geom/gr.gawk

cp data/geom/classic_p_3.csv data/geom/p_3.csv
gawk 'NR > 1 { print $0}' data/geom/gr_p_3.csv >> data/geom/p_3.csv

cp data/geom/classic_p_5.csv data/geom/p_5.csv
gawk 'NR > 1 { print $0}' data/geom/gr_p_5.csv >> data/geom/p_5.csv

echo -e ">>>Producing data for pdf plot..."
cut -d "," -f 2- logs/geom_pdf.log | \
  gawk -v filename=data/geom/pdf_native.csv -v DedupType='Geometric' \
       -f scripts/geom/pdf.gawk
cut -d "," -f 2- logs/geom_classic_pdf.log | \
  gawk -v filename=data/geom/pdf_classic.csv -v DedupType='CD' \
       -f scripts/geom/pdf.gawk
cut -d "," -f 2- logs/geom_GR_pdf.log | \
  gawk -v filename=data/geom/pdf_gr.csv -v DedupType='GD with GR' \
       -f scripts/geom/pdf.gawk

echo -e ">>>Producing data for dedup table vs distribution parameters plots..."
gawk -v DedupType='CD' -v filename=data/geom/dedup_table_variations_classic.csv \
     -f scripts/geom/dedup_table.gawk logs/geom_classic_dedup.log
gawk -v DedupType='GD with GR' -v filename=data/geom/dedup_table_variations_gr.csv \
     -f scripts/geom/dedup_table.gawk logs/geom_GR_Dedup.log


echo -e ">>>Producing data for generation size plot..."
gawk -v DedupType='CD' -v header="true" -v filename=data/gen_size/geom -f scripts/geom/gen_size.gawk logs/gen_size/classic/geom.out
gawk -v DedupType='GD with GR' -v header="false" -v filename=data/gen_size/geom -f scripts/geom/gen_size.gawk logs/gen_size/gr/geom.out


echo -e ">>>Starting the generation of R plots..."
cp scripts/R/geom/config.txt images/geom/
echo -e ">>>Producing CG and deduptable plots..."
cp data/geom/p_3.csv data/geom/gain_table.csv
gawk 'NR > 1 { print $0}' data/geom/p_5.csv >> data/geom/gain_table.csv
Rscript scripts/R/geom/gain_table_size_plots.R

echo -e ">>>Producing CG and deduptable range plots..."
cp data/geom/gain_table_classic.csv data/geom/gain_table_ribbon.csv
gawk 'NR > 1 { print $0}' data/geom/gain_table_gr.csv >> data/geom/gain_table_ribbon.csv
Rscript scripts/R/geom/gain_table_size_ribbon.R

echo -e ">>>Producing pdf plots..."
Rscript scripts/R/geom/pdf_ideal.R
cp data/geom/pdf_native.csv data/geom/pdf.csv
gawk 'NR > 1 { print $0}' data/geom/pdf_classic.csv >> data/geom/pdf.csv
gawk 'NR > 1 { print $0}' data/geom/pdf_gr.csv >> data/geom/pdf.csv
Rscript scripts/R/geom/pdf_plot.R

echo -e ">>>Producing dedup table vs distribution parameters plots..."
cp data/geom/dedup_table_variations_classic.csv data/geom/dedup_table_variations.csv
gawk 'NR > 1 { print $0}' data/geom/dedup_table_variations_gr.csv >> data/geom/dedup_table_variations.csv
Rscript scripts/R/geom/dedup_table_variations.R

echo -e ">>>Producing generation size vs distribution parameter (p)..."
Rscript scripts/R/geom/gen_size.R

echo -e "\n"
