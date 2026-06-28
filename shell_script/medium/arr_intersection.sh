#!/bin/bash
echo -n "Enter arr1: "
read -a arr1
echo -n "Enter arr2: "
read -a arr2
for i in "${arr1[@]}"; do
   for j in "${arr2[@]}"; do
      if (( i == j )); then
          printf "%d " "$i"
      fi
   done
done
