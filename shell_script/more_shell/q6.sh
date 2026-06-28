#!/bin/bash
file=$1
count=$(tr ' ' '\n' < $file | grep -E '^[[:upper:]]+$' | wc -l)
echo "$count upper case words"

