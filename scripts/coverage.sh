#!/bin/bash
#collect the profile data of all the tests and merge them
#to produce a single coverage report

export PATH="$PATH:/usr/lib/llvm-6.0/bin/"

rm -rf coverage
find build/test -name '*.profraw' | cpio -pdm coverage
find coverage/build/test -name \*.profraw | \
  xargs llvm-profdata merge -sparse -o coverage/all_tests.profdata

{
echo -e "Core source code coverage (src):\n"
llvm-cov report build/all_tests \
  --instr-profile=coverage/all_tests.profdata src
echo -e "\n\n\n"

echo -e "All source code coverage (src + paper_results):\n"
llvm-cov report build/all_tests \
  --instr-profile=coverage/all_tests.profdata src paper_results
} > coverage/coverage.txt
cat coverage/coverage.txt


#googletest can't properly execute all_tests binary.
#if it can, we can just use the following three lines to profile
#all the code
#LLVM_PROFILE_FILE=build/all_tests.profraw ./build/all_tests
#llvm-profdata merge -sparse build/all_tests.profraw -o build/all_tests.profdata
#llvm-cov report build/all_tests --instr-profile=build/all_tests.profdata src paper_results
