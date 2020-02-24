#create gain and dedup table for classic deduplication
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$4,$5,$6 > "data/binomial/classic_N_100000.csv"
  print "DedupType,Input",$4,$5,$6 > "data/binomial/classic_N_1000.csv"
  print "DedupType,n,Probability,Nblocks,Sdt,CGd" > "data/binomial/gain_table_classic.csv"
}

$2 == 100000 {
  print "CD,binomial with N = 100000 and p = 0.5",$4,$5,$6 > "data/binomial/classic_N_100000.csv"
}

$2 == 1000 {
  print "CD,binomial with N = 1000 and p = 0.5",$4,$5,$6 > "data/binomial/classic_N_1000.csv"
}

NR > 1 {
  print "CD",$2,$3,$4,$5,$6 > "data/binomial/gain_table_classic.csv"
}
