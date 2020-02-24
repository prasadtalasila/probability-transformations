#create gain and dedup table for generalized deduplication with Golomb Rice
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$4,$5,$6 > "data/binomial/gr_N_100000.csv"
  print "DedupType,Input",$4,$5,$6 > "data/binomial/gr_N_1000.csv"
  print "DedupType,n,Probability,Nblocks,Sdt,CGd" > "data/binomial/gain_table_gr.csv"
}

$2 == 100000 {
  print "GD with GR,binomial with N = 100000 and p = 0.5",$4,$5,$6 > "data/binomial/gr_N_100000.csv"
}

$2 == 1000 {
  print "GD with GR,binomial with N = 1000 and p = 0.5",$4,$5,$6 > "data/binomial/gr_N_1000.csv"
}

NR > 1 {
  print "GD with GR",$2,$3,$4,$5,$6 > "data/binomial/gain_table_gr.csv"
}
