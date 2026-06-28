#!/bin/bash
for i in *; do
   if [[ "$i" == *.txt ]]; then
       echo "$i"
   fi
done
for i in *; do
   if [[ "$i" == *.c ]]; then
       echo "$i"
   fi
done
for i in *; do
   if [[ "$i" == *.sh ]]; then
       echo "$i"
   fi
done
