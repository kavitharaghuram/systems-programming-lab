#!/bin/bash
gcd(){
a=$1
b=$2
while (( b != 0 )); do
   temp=$b
   b=$(( a % b ))
   a=$temp
done
echo "$a"
}
first=1
echo "Enter element"
read n
for (( i=1; i < n; i++ )); do 
  if (( $(gcd "$i" "$n") == 1 )); then
    if (( first == 1 )); then
       printf "%d" "$i"
       first=0
     else
       printf ", %d" "$i"
     fi
   fi
done
echo
