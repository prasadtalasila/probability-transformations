#create variations of deduplication table
BEGIN {
  FS=","
  OFS=","
}

function PrintN() {
  print (DedupType),$2,$3,$4,$5 > (filename)"_n.csv"
}

function PrintP() {
  print (DedupType),$2,$3,$4,$5 > (filename)"_p.csv"
}

NR == 1 {
  print "DedupType,N,Probability,Nblocks,Sdt" > (filename)"_n.csv"
  print "DedupType,N,Probability,Nblocks,Sdt" > (filename)"_p.csv"
}

#extract all binomial n with p = 0.5
#NR > 1 && $3 == 0.5 && $4 == 10000 {
#  PrintN()
#}

NR > 1 && $3 == 0.5 && $4 == 100000000 {
  PrintN()
}

#extract all binomial p with n = 1000
#NR > 1 && $2 == 1000 && $4 == 10000 {
#  PrintP()
#}

NR > 1 && $2 == 1000 && $4 == 100000000 {
  PrintP()
}

