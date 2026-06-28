#!/bin/bash
if [ $# -ne 1 ]; then
   echo "Provid valid arg"
   exit 1
fi
file=$1
if [ ! -f "$file" ]; then
  echo "not a valid file"
  exit 1
fi

count=$(wc -l < "$file")
echo "$count"
