#!/bin/bash
file=$1
if [ ! -f $file ]; then
 echo "Not a file name"
 exit 1
fi

grep '^[aeiouAEIOU]' "$file"
