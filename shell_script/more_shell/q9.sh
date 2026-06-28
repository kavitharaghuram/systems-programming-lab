#!/bin/bash
file=$1
tr ' ' '\n' < "$file" | awk '{ if (length($0) > max) { max = length($0); word = $0 } } END { print word }'
