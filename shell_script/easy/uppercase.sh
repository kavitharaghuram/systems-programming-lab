#!/bin/bash
echo -n "Enter ur string"
read str
echo "$str" | tr '[:lower:]' '[:upper:]'
