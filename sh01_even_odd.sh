#!/bin/bash
# Reads numbers from a file called 'numbers', writes even to 'even', odd to 'odd'
# Usage: bash sh01_even_odd.sh
# First create input: echo -e "12\n7\n9\n20\n15\n8" > numbers

> even
> odd

while read n
do
    if [ $((n % 2)) -eq 0 ]
    then
        echo "$n" >> even
    else
        echo "$n" >> odd
    fi
done < numbers

echo "Even numbers saved to 'even':"
cat even
echo "Odd numbers saved to 'odd':"
cat odd
