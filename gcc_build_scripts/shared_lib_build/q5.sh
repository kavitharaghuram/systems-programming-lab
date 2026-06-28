#!/bin/bash

gcc -c arith.c -o arith.o
gcc -shared -o libarith.so arith.o
if [ $? -ne 0 ]; then
  echo "failed to create"
  exit 1
fi
gcc -c main.c -o main.o
gcc main.o -L. -larith -o exec
if [ $? -ne 0 ]; then
  echo "failed"
  exit 1
fi
