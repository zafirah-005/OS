#!/bin/bash
# Prints sum of first N even numbers. N is passed as command-line argument.
# Usage: bash sh07_sum_even.sh 5

sum_even() {
    local limit=$1
    local sum=0
    local count=0
    local num=2

    while [ $count -lt $limit ]; do
        sum=$((sum + num))
        num=$((num + 2))
        count=$((count + 1))
    done

    echo $sum
}

if [ -z "$1" ]; then
    echo "Usage: bash sh07_sum_even.sh <N>"
    exit 1
fi

n=$1
result=$(sum_even $n)
echo "Sum of first $n even numbers = $result"
