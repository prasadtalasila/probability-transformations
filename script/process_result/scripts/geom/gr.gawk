#create gain and dedup table for generalized deduplication with Golomb Rice
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$2,$3,$4 > "data/geom/gr_p_3.csv"
  print "DedupType,Input",$2,$3,$4 > "data/geom/gr_p_5.csv"
  print "DedupType,Probability,Nblocks,Sdt,CGd" > "data/geom/gain_table_gr.csv"
}

/^0.001000/ {
  print "GD with GR,geometric with p = 0.001",$2,$3,$4 > "data/geom/gr_p_3.csv"
}

/^0.000010/ {
  print "GD with GR,geometric with p = 0.00001",$2,$3,$4 > "data/geom/gr_p_5.csv"
}

NR > 1 {
  print "GD with GR",$1,$2,$3,$4 > "data/geom/gain_table_gr.csv"
}
