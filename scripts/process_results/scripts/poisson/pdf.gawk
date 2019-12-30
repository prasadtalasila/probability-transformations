#create probability density table
#use the first 100 entries of probability density vector
BEGIN {
  FS=","
  OFS=","
  start=4
  end=103
}

function createLine() {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",poisson with lambda = "$2,$3,(Block),$field > (filename)
  }
}

NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$2 == 1 && $3 == 100000000 {
  createLine()
}

$2 == 10 && $3 == 100000000 {
  createLine()
}

