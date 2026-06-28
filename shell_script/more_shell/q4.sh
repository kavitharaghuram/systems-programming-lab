#!/bin/bash
file=$1
word=$2
grep -iv "$word" "$file"

