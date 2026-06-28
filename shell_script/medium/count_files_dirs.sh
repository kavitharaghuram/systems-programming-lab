#!/bin/bash
file=0
dir=0
for i in *; do
  if [ -f "$i" ]; then
     (( file++ ))
  elif [ -d "$i" ]; then
     (( dir++ ))
   fi
done

echo "$file files and $dir directories"
