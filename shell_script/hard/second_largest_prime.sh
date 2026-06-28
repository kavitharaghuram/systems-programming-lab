#!/bin/bash
isprime(){
local n=$1
if (( n < 2 )); then
  return 1
fi
for (( i=2 ; i*i <= n ; i++ )); do
    if (( n % i == 0 )); then
       return 1
    fi
done
return 0
}

echo -n "Enter arr"
read -a arr
primes=()

for k in "${arr[@]}"; do
  if isprime "$k"; then
     primes+=("$k")
  fi
done

if (( ${#primes[@]} < 2 )); then
  echo "nto enoguh primes"
  exit 1
fi

sorted_primes=($(printf "%s\n" "${primes[@]}" | sort -nr))
echo "Secind largest prime is ${sorted_primes[1]}"
