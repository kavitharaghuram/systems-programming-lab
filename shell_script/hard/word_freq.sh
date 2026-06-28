#!/bin/bash
file=$1
tr ' ' '\n' < "$file" | sort | uniq -c | sort -nr | awk '{ print $2, $1 }'
