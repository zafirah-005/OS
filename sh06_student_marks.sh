#!/bin/bash
# Enter student name and 3 subject marks, compute total, percentage, and class
# Usage: bash sh06_student_marks.sh

echo "Enter student name:"
read name

echo "Enter marks for subject 1 (out of 100):"
read m1
echo "Enter marks for subject 2 (out of 100):"
read m2
echo "Enter marks for subject 3 (out of 100):"
read m3

total=$((m1 + m2 + m3))
percentage=$((total / 3))

echo ""
echo "Student: $name"
echo "Total: $total / 300"
echo "Percentage: $percentage%"

if [ $percentage -ge 60 ]; then
    echo "Result: FIRST CLASS"
elif [ $percentage -ge 50 ]; then
    echo "Result: SECOND CLASS"
elif [ $percentage -ge 40 ]; then
    echo "Result: PASS CLASS"
else
    echo "Result: FAIL"
fi
