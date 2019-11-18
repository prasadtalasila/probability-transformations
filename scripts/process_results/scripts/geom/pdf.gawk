BEGIN {
  FS=","
  OFS=","
  start=3
  end=32
}

function createLine(p) {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",geometric with p = " (p),$2,(Block),$field > (filename)
  }
}
NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

/^0.001000/ && $2 == 10000000 {
  createLine(0.001)
}

/^0.000010/ && $2 == 10000000 {
  createLine(0.00001)
}

