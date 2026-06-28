#!/bin/bash
echo -n "Enter ur arr: "
read -a arr
for i in "${arr[@]}"; do
    sum=0
    for (( j=1; j <= i/2; j++ )); do
      if (( i % j == 0 )); then
        (( sum += j ))
      fi
    done
    if (( sum == i )); then
      printf "%d is perfect " "$i"
    else 
      printf "%d is not perfect " "$i"
    fi
done

