#!/bin/bash
file=$1
count=$(tr ' ' '\n' < $file | grep -i 'a' $file | wc -l)
