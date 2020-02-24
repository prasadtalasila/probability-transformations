#!/bin/bash
# sequence of commands to complete the waf build cycle
# to be run from the top-level of project directory

./waf distclean

if [ $0 ]
then
  ./waf configure
fi

if [ $0 ]
then
  ./waf build
fi

if [ $0 ]
then
  ./waf test
fi
