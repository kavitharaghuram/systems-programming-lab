#!/bin/bash
echo -n "Enter input: "
read input
input=$(echo "$input" | tr '[' ' ')
input=$(echo "$input" | tr ']' ' ')
IFS=',' read -ra arr <<< "$input"
found=0
prod=1
for i in "${arr[@]}"; do
  if (( i != 0 )); then
     found=1
     (( prod = prod * i ))
  fi
done

if (( found == 0 )); then
    echo "0"
else 
   echo "$prod"
fi
