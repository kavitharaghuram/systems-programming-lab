#!/bin/bash
if [ $# -lt 1 ]; then
  echo "enter valid args"
  exit 1
fi

OBJ_FILES=""
for file in "$@"; do
   if [ ! -f $file ]; then
      echo "$file is not a file"
      exit 1
   fi 
   if [[ $file != *.c ]]; then
      echo "$file is not a c file"
      exit 1
   fi
done

for file in "$@"; do
  name=${file%.c}
  obj=$name.o
  if [ ! -f "$obj" ] || [ $file -nt $ obj ]; then
      gcc -c $file -o $obj
        if [ $? -ne 0 ]; then
            echo "compilation failed for $file"
            exit 1
        fi
  else
    echo "Skipping $file"
  fi

OBJ_FILES="$OBJ_FILES $obj"
done

gcc $OBJ_FILES -o project_exec
if [ $? -ne 0 ]; then
   echo "compilation failed"
   exit 1
fi

echo "success"
