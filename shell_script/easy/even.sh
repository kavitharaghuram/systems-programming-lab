#!/bin/bash
for (( i=2; i <= 50; i++ )); do
   if (( i % 2 == 0 )); then
      printf "%d " "$i"
   fi
done
