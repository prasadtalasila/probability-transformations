#create variations of deduplication table
BEGIN {
  FS=","
  OFS=","
}

function PrintLine() {
  print (DedupType),1/$3,$4,$5 > (filename)
}

NR == 1 {
  print "DedupType,Probability,Nblocks,Sdt" > (filename)
}

NR > 1 && $4 == 10000 {
  PrintLine()
}

NR > 1 && $4 == 10000000 {
  PrintLine()
}

