
#create necessary directories
mkdir data images
mkdir -p data/gen_size

#process logs from binomial distribution
bash scripts/binomial/process.sh

#process logs from geometric distribution
bash scripts/geom/process.sh

#process logs from poisson distribution
bash scripts/poisson/process.sh

#process logs from uniform distribution
bash scripts/uniform/process.sh

#combine data to create "set-1" plots
bash scripts/set-1/process.sh
