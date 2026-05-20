#!/bin/bash
# Convert decimal to binary and binary to decimal
# Usage: bash sh05_dec_bin.sh

echo "Enter a decimal number:"
read dec

# Decimal to Binary
num=$dec
binary=""
while [ $num -gt 0 ]; do
    bit=$((num % 2))
    binary="$bit$binary"
    num=$((num / 2))
done
[ -z "$binary" ] && binary="0"
echo "Decimal $dec = Binary $binary"

# Binary to Decimal (use the binary we just made)
bin=$binary
decimal=0
len=${#bin}
for ((i=0; i<len; i++)); do
    bit="${bin:$i:1}"
    decimal=$((decimal * 2 + bit))
done
echo "Binary $binary = Decimal $decimal"
