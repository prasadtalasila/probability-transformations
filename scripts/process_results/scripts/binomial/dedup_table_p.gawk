BEGIN {
  FS=","
  OFS=","
}

function PrintLine() {
  print (DedupType),$2,$3,$4,$5 > (filename)
}

NR == 1 {
  print "DedupType,N,Probability,Nblocks,Sdt" > (filename)
}

NR > 1 && $3 == 0.5 && $4 == 10000 {
  PrintLine()
}

NR > 1 && $3 == 0.5 && $4 == 10000000 {
  PrintLine()
}

