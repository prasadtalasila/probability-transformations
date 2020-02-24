#create gain and dedup table for generalized deduplication with Golomb Rice
BEGIN {
  FS=","
  OFS=","
}
NR == 1 {
  print "DedupType,Input",$4,$5,$6 > "data/uniform/gr_p_3.csv"
  print "DedupType,Input",$4,$5,$6 > "data/uniform/gr_p_5.csv"
  print "DedupType,Probability,Nblocks,Sdt,CGd" > "data/uniform/gain_table_gr.csv"
}

$3 == 1000 {
  print "GD with GR,uniform with p = 0.001",$4,$5,$6 > "data/uniform/gr_p_3.csv"
}

$3 == 100000 {
  print "GD with GR,uniform with p = 0.00001",$4,$5,$6 > "data/uniform/gr_p_5.csv"
}

NR > 1 {
  print "GD with GR",1/$3,$4,$5,$6 > "data/uniform/gain_table_gr.csv"
}
