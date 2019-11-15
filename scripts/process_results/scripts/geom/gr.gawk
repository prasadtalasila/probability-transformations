BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$2,$3,$4 > "data/geom/gr_p_3.csv"
  print "DedupType,Input",$2,$3,$4 > "data/geom/gr_p_5.csv"
}

/^0.001000/ {
  print "GD with GR,geometric with p = 0.001",$2,$3,$4 > "data/geom/gr_p_3.csv"
}

/^0.000010/ {
  print "GD with GR,geometric with p = 0.00001",$2,$3,$4 > "data/geom/gr_p_5.csv"
}
