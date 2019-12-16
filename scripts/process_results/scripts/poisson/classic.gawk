#create gain and dedup table for classic deduplication
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$3,$4,$5 > "data/poisson/classic.csv"
  print "DedupType,Input",$3,$4,$5 > "data/poisson/classic_1.csv"
  print "DedupType",$2,$3,$4,$5 > "data/poisson/classic_ribbon.csv"
}

NR > 1 {
  print "CD",$2,$3,$4,$5 > "data/poisson/classic_ribbon.csv"
}

$2 == 1 {
  print "CD,poisson with lambda = 1",$3,$4,$5 > "data/poisson/classic.csv"
  print "CD,poisson with lambda = 1",$3,$4,$5 > "data/poisson/classic_1.csv"
}

$2 == 10 {
  print "CD,poisson with lambda = 10",$3,$4,$5 > "data/poisson/classic.csv"
}
