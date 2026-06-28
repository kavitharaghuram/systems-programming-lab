#!/bin/bash
if [ $# -ne 2 ]; then
   echo "Not enough args"
   exit 1
fi
file=$1
flag=$2

if [ ! -f "$file" ]; then
   echo "not a file"
   exit 1
fi
if [[ "$file" != *.c ]]; then
   echo "not a c file"
   exit 1
fi

name=${file%.c}
case "$flag" in
    -E)
        gcc -E "$file" -o "$name.i"
        ;;
    -S)
        gcc -S "$file" -o "$name.s"
        ;;
    -c)
        gcc -c "$file" -o "$name.o"
        ;;
    *) 
        echo "Invalid flag"
        ;;
esac
