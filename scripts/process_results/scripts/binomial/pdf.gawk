#create probability density table
#use the first 200 entries of probability density vector
BEGIN {
  FS=","
  OFS=","
  start=5
  end=204
  select_50=1
  select_100=1
}

function createLine() {
  pdf=""
  Block=0
  for (field=start; field<=end && field<=NF; field++) {
    Block = Block + 1 
    print (DedupType) ",binomial with N = " $2 " and p = " $3,$4,(Block),$field > (filename)
  }
}
NR == 1 {
  print "DedupType,Input,Nblocks,Block,Probability" > (filename)
}

$2 == 50 && $3 == 0.5 && $4 == 100000000 {
  if (select_50) {
    createLine()
    select_50=0
  } 
  else
    next
}

$2 == 100 && $3 == 0.1 && $4 == 100000000 {
  if (select_100) {
    createLine()
    select_100=0
  } 
  else
    next
}

