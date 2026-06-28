#!/bin/bash
echo -n "enter str: "
read str
rev=$(echo "$str" | rev)
if [ "$rev" == "$str" ]; then
  echo "Palindrome"
else 
  echo "Not a palindrome"
fi

