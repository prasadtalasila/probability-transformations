BEGIN {
  FS=","
  OFS=","
}

function PrintLine() {
  print (DedupType),$2,$3,$4 > (filename)
}

NR == 1 {
  print "DedupType,Probability,Nblocks,Sdt" > (filename)
}

NR > 1 && $3 == 10000 {
  PrintLine()
}

NR > 1 && $3 == 1000000 {
  PrintLine()
}

NR > 1 && $3 == 10000000 {
  PrintLine()
}

