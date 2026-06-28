#!/bin/bash
echo "Enter a, b, c"
read -a arr
for (( i=0; i < 3; i++ )); do
  for (( j=0; j< 3-i-1; j++ )); do
      if (( arr[j] > arr[j+1] )); then
         temp=${arr[j]}
         arr[j]=${arr[j+1]}
         arr[j+1]=$temp
      fi
  done
done

a=${arr[0]}
b=${arr[1]}
c=${arr[2]}

if (( a+b<=c || b+c<=a || c+a<=b )); then
   echo "Not a triangle"  
   exit 1
fi

if (( a*a + b*b == c*c )); then
   echo "its a pyth triangle"
else 
   echo "its a triangle, doesnt follow pyth"
fi

