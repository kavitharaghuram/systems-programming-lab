#!/bin/bash
file=$1
word=$2
count=$(grep -i -w "$word" "$file" | wc -l)
echo "$count lines contain $word"

