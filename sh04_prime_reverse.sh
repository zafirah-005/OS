#!/bin/bash
# Checks if a number is prime AND prints its reverse
# Usage: bash sh04_prime_reverse.sh

echo "Enter a number:"
read num

# --- Prime Check ---
is_prime=1
if [ $num -le 1 ]; then
    is_prime=0
else
    for ((i=2; i*i<=num; i++)); do
        if [ $((num % i)) -eq 0 ]; then
            is_prime=0
            break
        fi
    done
fi

if [ $is_prime -eq 1 ]; then
    echo "$num is a PRIME number"
else
    echo "$num is NOT a prime number"
fi

# --- Reverse ---
rev=0
temp=$num
while [ $temp -gt 0 ]; do
    digit=$((temp % 10))
    rev=$((rev * 10 + digit))
    temp=$((temp / 10))
done

echo "Reverse of $num is: $rev"
