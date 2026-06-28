#!/bin/bash
if [ $# -lt 1 ]; then
   echo "No argument"
   exit 1
fi

file=$1
if [ ! -f $file ]; then
  echo "Not a file"
  exit 1
fi

if [[ $file != *.c ]]; then
   echo "Not a c file"
   exit 1
fi
name=${file%.c}
gcc -E $file -o $name.i 
gcc -S $file -o $name.s
gcc -c $file -o $name.o
echo "all done"
gcc $file -o final_exec
