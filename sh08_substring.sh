#!/bin/bash
# Check and count how many times a substring appears in a string
# Usage: bash sh08_substring.sh "hello world hello" "hello"

main_str=$1
sub_str=$2

if [ -z "$main_str" ] || [ -z "$sub_str" ]; then
    echo "Usage: bash sh08_substring.sh \"main string\" \"substring\""
    exit 1
fi

count=0
temp="$main_str"

while [[ "$temp" == *"$sub_str"* ]]; do
    temp="${temp#*$sub_str}"
    count=$((count + 1))
done

if [ $count -gt 0 ]; then
    echo "Substring \"$sub_str\" found in \"$main_str\""
    echo "Occurrence count: $count"
else
    echo "Substring \"$sub_str\" NOT found in \"$main_str\""
fi
