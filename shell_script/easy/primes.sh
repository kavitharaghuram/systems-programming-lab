#!/bin/bash
isprime(){
local n=$1
if (( n < 2 )); then 
  return 1
fi

for (( k=2; k*k <= n; k++ )); do
   if (( n % k == 0 )); then
      return 1
    fi
done
return 0
}
first=1
echo "Enter n"
read n
for (( i=2; i < n; i++ )); do
  if isprime "$i"; then
     if (( first == 1 )); then
        printf "%d" "$i"
        first=0
     else
        printf ", %d" "$i"
     fi
   fi
done

