
#create necessary directories
mkdir data images

#process logs from binomial distribution
gawk -f scripts/binomial_classic.gawk logs/binomial_classic_dedup.log
gawk -f scripts/binomial_gr.gawk logs/binomial_GR_Dedup.log

cp data/binomial_classic_N_100000.csv data/binomial_N_100000.csv
gawk 'NR > 1 { print $0}' data/binomial_gr_N_100000.csv >> data/binomial_N_100000.csv

cp data/binomial_classic_N_1000.csv data/binomial_N_1000.csv
gawk 'NR > 1 { print $0}' data/binomial_gr_N_1000.csv >> data/binomial_N_1000.csv


#process logs from geometric distribution
cut -d "," -f 2- logs/geom_classic_dedup.log | gawk -f scripts/geom_classic.gawk
cut -d "," -f 2- logs/geom_GR_Dedup.log | gawk -f scripts/geom_gr.gawk

cp data/geom_classic_p_3.csv data/geom_p_3.csv
gawk 'NR > 1 { print $0}' data/geom_gr_p_3.csv >> data/geom_p_3.csv

cp data/geom_classic_p_5.csv data/geom_p_5.csv
gawk 'NR > 1 { print $0}' data/geom_gr_p_5.csv >> data/geom_p_5.csv


#process logs from poisson distribution
gawk -f scripts/poisson_classic.gawk logs/poisson_classic_dedup.log
gawk -f scripts/poisson_gr.gawk logs/poisson_GR_Dedup.log

cp data/poisson_classic.csv data/poisson_1.csv
gawk 'NR > 1 { print $0}' data/poisson_gr.csv >> data/poisson_1.csv

#process logs from uniform distribution
gawk -f scripts/uniform_classic.gawk logs/uniform_classic_dedup.log
gawk -f scripts/uniform_gr.gawk logs/uniform_GR_Dedup.log

cp data/uniform_classic_p_3.csv data/uniform_p_3.csv
gawk 'NR > 1 { print $0}' data/uniform_gr_p_3.csv >> data/uniform_p_3.csv

cp data/uniform_classic_p_5.csv data/uniform_p_5.csv
gawk 'NR > 1 { print $0}' data/uniform_gr_p_5.csv >> data/uniform_p_5.csv


#combine data to create "set-1" plots
mkdir -p data/set-1
mkdir -p images/set-1
cp scripts/R/set-1/config.txt images/set-1/
cp data/binomial_N_100000.csv data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/geom_p_5.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/poisson_1.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/uniform_p_5.csv >> data/set-1/data.csv
Rscript scripts/R/set-1/gain_table_size_plots.R

#combine data to create "binomial" plots
mkdir -p images/binomial
cp scripts/R/binomial/config.txt images/binomial/
cp data/binomial_N_100000.csv data/binomial.csv
gawk 'NR > 1 { print $0}' data/binomial_N_1000.csv >> data/binomial.csv
Rscript scripts/R/binomial/gain_table_size_plots.R

#combine data to create "geometric" plots
mkdir -p images/geom
cp scripts/R/geom/config.txt images/geom/
cp data/geom_p_3.csv data/geom.csv
gawk 'NR > 1 { print $0}' data/geom_p_5.csv >> data/geom.csv
Rscript scripts/R/geom/gain_table_size_plots.R

#combine data to create "poisson" plots
mkdir -p images/poisson
cp scripts/R/poisson/config.txt images/poisson/
cp data/poisson_1.csv data/poisson.csv
Rscript scripts/R/poisson/gain_table_size_plots.R

#combine data to create "uniform" plots
mkdir -p images/uniform
cp scripts/R/uniform/config.txt images/uniform/
cp data/uniform_p_3.csv data/uniform.csv
gawk 'NR > 1 { print $0}' data/uniform_p_5.csv >> data/uniform.csv
Rscript scripts/R/uniform/gain_table_size_plots.R


