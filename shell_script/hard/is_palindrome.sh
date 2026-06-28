#!/bin/bash
file=$1
old=$2
new=$3
output=$4

sed "s/$old/$new/g" $file > "$output"
