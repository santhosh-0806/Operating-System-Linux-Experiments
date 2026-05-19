#!/bin/bash
# Shell Script: Check Leap Year

echo "===== Leap Year Checker ====="
echo "Enter a year:"
read year

if (( (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0) )); then
    echo "$year is a LEAP YEAR."
else
    echo "$year is NOT a leap year."
fi
