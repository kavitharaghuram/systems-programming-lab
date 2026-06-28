#!/bin/bash
file=$1
word=$2
grep -n "$word" "$file" | cut -d: -f1
