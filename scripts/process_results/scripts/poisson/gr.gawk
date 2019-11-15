BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$3,$4,$5 > "data/poisson/gr.csv"
}

$2 == 1 {
  print "GD with GR,poisson with lambda = 1",$3,$4,$5 > "data/poisson/gr.csv"
}
