#!/bin/bash
if [ $# -ne 1 ]; then
  echo "enter valid arg"
  exit 1
fi
file=$1
if [ ! -f $file ]; then
  echo "not a file"
  exit 1
fi
if [[ $file != *.c ]]; then
  echo "not a c file"
  exit 1
fi

log_file="compile.log"
>"$log_file"
name=${file%.c}
gcc -E $file -o $name.i 2>> $log_file
gcc -S $file -o $name.s 2>> $log_file
gcc -c $file -o $name.o 2>> $log_file

w=$(grep -i "Warnings" "$log_file" | wc -l)
e=$(grep -i "errors" "$log_file" | wc -l)
echo "$w warnings and $e errors"
