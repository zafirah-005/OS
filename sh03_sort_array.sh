#!/bin/bash
# Sorts an array of numbers using Bubble Sort
# Usage: bash sh03_sort_array.sh

echo "Enter number of elements:"
read n

echo "Enter $n numbers:"
arr=()
for ((i=0; i<n; i++)); do
    read num
    arr+=($num)
done

# Bubble Sort
for ((i=0; i<n-1; i++)); do
    for ((j=0; j<n-i-1; j++)); do
        if [ ${arr[$j]} -gt ${arr[$((j+1))]} ]; then
            temp=${arr[$j]}
            arr[$j]=${arr[$((j+1))]}
            arr[$((j+1))]=$temp
        fi
    done
done

echo "Sorted array:"
echo "${arr[@]}"
