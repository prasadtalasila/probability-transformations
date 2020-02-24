#create probability density table
#use the first 100 entries of probability density vector
BEGIN {
  FS=","
  OFS=","
  start=3
  end=102
  select_3=1
  select_5=1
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

#/^0.001000/ && $2 == 10000000 {
#  if (select_3) {
#    createLine(0.001)
#    select_3=0
#  } 
#  else
#    next
#}

/^0.000010/ && $2 == 100000000 {
  if (select_5) {
    createLine(0.00001)
    select_5=0
  } 
  else
    next
}

