#!/bin/bash
file=$1
count=$(tr ' ' '\n' < "$file" | grep -i '^[aeiouAEIOU]' | wc -l)
echo "$count words start w vowels"
