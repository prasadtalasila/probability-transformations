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
    print (DedupType) ",binomial with N = " (N) " and p = 0.5",$4,(Block),$field > (filename)
  }
}
NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$2 == 100000 && $4 == 100000000 {
  createLine(100000)
}

$2 == 1000 && $4 == 100000000 {
  createLine(1000)
}

