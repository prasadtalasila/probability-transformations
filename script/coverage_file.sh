#!/bin/bash
# show the test coverage per line of a file

# Known bug:
# ----------
# due to reasons only known to llvm-cov, when a file
# with zero test coverage is given, llvm-cov shows
# the coverage results of all the files.

export PATH="$PATH:/usr/lib/llvm-6.0/bin/"

if [ "$#" -ne 1 ]
then
  echo "usage: coverage_file.sh <file_name>"
  exit 1
fi

llvm-cov show --show-line-counts build/all_tests \
  --instr-profile=coverage/all_tests.profdata \
  $1

#llvm-cov show --show-line-counts build/all_tests \
#  --instr-profile=coverage/all_tests.profdata \
#  src/pt/generators/std/binomial.cpp
