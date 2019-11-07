BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$3,$4,$5 > "data/poisson_classic.csv"
}

$2 == 1 {
  print "CD,poisson with lambda = 1",$3,$4,$5 > "data/poisson_classic.csv"
}
