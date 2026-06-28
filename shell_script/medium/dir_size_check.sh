#!/bin/bash
dir=$1
if [ ! -d "$dir" ]; then
  echo "not a dir"
  exit 1
fi

size=$(du -sk "$dir" | cut -f1)
if (( size > 100 )); then 
  echo "size exceeds 100kb"
else 
  echo "size ok"
fi

