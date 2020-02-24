#create probability density table
#use the first 500 entries of probability density vector
BEGIN {
  FS=","
  OFS=","
  start=5
  end=504
}

function createLine(p) {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",uniform with p = " (p),$4,(Block),$field > (filename)
  }
}

NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$3 == 100000 && $4 == 100000000 {
  createLine(0.00001)
}

$3 == 1000 && $4 == 100000000 {
  createLine(0.001)
}

