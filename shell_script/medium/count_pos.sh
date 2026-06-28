#!/bin/bash
echo "enter input"
read input
input=$(echo "$input" | tr -d '[]')
IFS=',' read -ra arr <<< "$input"
count=0
for i in "${arr[@]}"; do
 if (( i > 0 )); then
    (( count ++ ))
 fi
done
echo "$count"
