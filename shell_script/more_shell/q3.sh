#!/bin/bash
file=$1
count=$(tr ' ' '\n' < "$file" | grep -i 'ing$' | wc -l)
echo "$count words end in ing"

