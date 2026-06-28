#!/bin/bash
echo -n "Enter arr: "
read -a arr
largest=${arr[0]}
for i in "${arr[@]}"; do
   if (( i > largest )); then 
        largest=$i
   fi
done
echo "$largest"
