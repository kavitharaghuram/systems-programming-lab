#!/bin/bash
echo -n "Enter ur arr"
read -a arr
smallest=${arr[0]}
largest=${arr[0]}
for i in "${arr[@]}"; do
 if (( i > largest )); then
    largest=$i
 fi
 if (( i < smallest )); then
    smallest=$i
 fi
done
echo "smallest= $smallest and largest= $largest"

