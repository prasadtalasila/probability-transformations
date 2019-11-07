BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$4,$5,$6 > "data/binomial_classic_N_100000.csv"
  print "DedupType,Input",$4,$5,$6 > "data/binomial_classic_N_1000.csv"
}

$2 == 100000 {
  print "CD,binomial with N = 100000 and p = 0.5",$4,$5,$6 > "data/binomial_classic_N_100000.csv"
}

$2 == 1000 {
  print "CD,binomial with N = 1000 and p = 0.5",$4,$5,$6 > "data/binomial_classic_N_1000.csv"
}
