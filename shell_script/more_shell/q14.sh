#!/bin/bash
file=$1
tr ' ' '\n' < $file | awk 'length($0) > 5'

