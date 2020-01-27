#create data for generation size plot
BEGIN {
  FS=","
  OFS=","
}

NR == 1 && (header) == "true" {
  print "dedup_type",$3,$4,$5 >> (filename)".csv"
}

NR > 1 {
  print (DedupType),$3,$4,$5 >> (filename)".csv"
}

