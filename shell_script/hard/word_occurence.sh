#!/bin/bash
if [ $# -ne 2 ]; then
  echo "No arg provided"
  exit 1
fi
file=$1
word=$2
if [ ! -f "$file" ]; then
  echo "not a file"
  exit 1
fi
echo -n "word found at line num: "
grep -inw "$word" "$file" | cut -d: -f1 | tr '\n'  ' ' 
echo -n "total num of occurences: "
count=$(grep -o -w "$word" "$file" | wc -l)
echo "$count"
