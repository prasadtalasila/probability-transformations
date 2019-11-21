BEGIN {
  FS=","
  OFS=","
  start=5
  end=34
}

function createLine(N) {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",binomial with N = " (N) " and p = " $3,$4,(Block),$field > (filename)
  }
}
NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$2 == 900000 && $3 == 0.9 && $4 == 10000000 {
  createLine(900000)
}

$2 == 100 && $3 == 0.1 && $4 == 10000000 {
  createLine(100)
}

