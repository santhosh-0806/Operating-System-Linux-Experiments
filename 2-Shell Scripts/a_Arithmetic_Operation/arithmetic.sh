#!/bin/bash
# Shell Script: Arithmetic Operations

echo "===== Arithmetic Calculator ====="
echo "Enter first number:"
read a
echo "Enter second number:"
read b

echo ""
echo "Addition       : $((a + b))"
echo "Subtraction    : $((a - b))"
echo "Multiplication : $((a * b))"

if [ $b -eq 0 ]; then
    echo "Division       : Cannot divide by zero"
    echo "Modulus        : Cannot divide by zero"
else
    echo "Division       : $((a / b))"
    echo "Modulus        : $((a % b))"
fi

echo ""
echo "Power (a^b)    : $(echo "$a ^ $b" | bc)"
