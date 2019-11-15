
#create necessary directories
mkdir data images

#process logs from binomial distribution
bash scripts/binomial/process.sh

#process logs from geometric distribution
bash scripts/geom/process.sh

#process logs from poisson distribution
bash scripts/poisson/process.sh

#process logs from uniform distribution
bash scripts/uniform/process.sh

#combine data to create "set-1" plots
mkdir -p data/set-1
mkdir -p images/set-1
cp scripts/R/set-1/config.txt images/set-1/
cp data/binomial/N_100000.csv data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/geom/p_5.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/poisson/1.csv >> data/set-1/data.csv
gawk 'NR > 1 { print $0}' data/uniform/p_5.csv >> data/set-1/data.csv
Rscript scripts/R/set-1/gain_table_size_plots.R

