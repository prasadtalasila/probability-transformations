#create gain and dedup table for generalized deduplication with Golomb Rice
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$3,$4,$5 > "data/poisson/gr.csv"
  print "DedupType,Input",$3,$4,$5 > "data/poisson/gr_1.csv"
  print "DedupType",$2,$3,$4,$5 > "data/poisson/gr_ribbon.csv"
}

NR > 1 {
  print "GD with GR",$2,$3,$4,$5 > "data/poisson/gr_ribbon.csv"
}

$2 == 1 {
  print "GD with GR,poisson with lambda = 1",$3,$4,$5 > "data/poisson/gr.csv"
  print "GD with GR,poisson with lambda = 1",$3,$4,$5 > "data/poisson/gr_1.csv"
}

$2 == 10 {
  print "GD with GR,poisson with lambda = 10",$3,$4,$5 > "data/poisson/gr.csv"
}
