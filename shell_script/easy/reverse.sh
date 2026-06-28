#!/bin/bash
echo "Enter ur string: "
read str
rev=$(echo "$str" | rev)
echo "$rev"
