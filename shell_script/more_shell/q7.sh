#!/bin/bash
file=$1
if [ ! -f "$file" ]; then
   exit 1
fi

sort "$file" | uniq -d
