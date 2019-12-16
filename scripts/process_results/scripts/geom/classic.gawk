#create gain and dedup table for classic deduplication
BEGIN {
  FS=","
  OFS=","
}

NR == 1 {
  print "DedupType,Input",$2,$3,$4 > "data/geom/classic_p_3.csv"
  print "DedupType,Input",$2,$3,$4 > "data/geom/classic_p_5.csv"
  print "DedupType,Probability,Nblocks,Sdt,CGd" > "data/geom/gain_table_classic.csv"
}

/^0.001000/ {
  print "CD,geometric with p = 0.001",$2,$3,$4 > "data/geom/classic_p_3.csv"
}

/^0.000010/ {
  print "CD,geometric with p = 0.00001",$2,$3,$4 > "data/geom/classic_p_5.csv"
}

NR > 1 {
  print "CD",$1,$2,$3,$4 > "data/geom/gain_table_classic.csv"
}
