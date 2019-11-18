BEGIN {
  FS=","
  OFS=","
  start=4
  end=33
}

function createLine(N) {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",poisson with lambda = 1",$3,(Block),$field > (filename)
  }
}
NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$2 == 1 && $3 == 100000000 {
  createLine(100000)
}

