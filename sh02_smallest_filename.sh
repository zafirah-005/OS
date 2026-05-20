#!/bin/bash
# Finds the file with the shortest filename (string length) in current directory
# Usage: bash sh02_smallest_filename.sh

smallest=""
min_len=99999

for file in *
do
    if [ -f "$file" ]; then
        len=${#file}
        if [ $len -lt $min_len ]; then
            min_len=$len
            smallest=$file
        fi
    fi
done

echo "Smallest filename (by length): $smallest (length: $min_len)"
