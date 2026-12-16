#!/bin/bash

if [ "$#" -ne 1 ]; then
    echo "Usage: $0 Num_Threads"
    exit 1
fi

Num_Threads=$1

if [ "$Num_Threads" != "1" ] && [ "$Num_Threads" != "4" ]; then
    echo "Please use 1 or 4 threads."
    exit 1
fi

echo "Starting Question 3 Matrix Multiplication Experiment"

gcc -O3 -fopenmp q3.c -o q3

if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

for N in 128 256 512 1024 1536 2048
do
    echo "Running matrix size N=$N with $Num_Threads thread(s)"
    ./q3 "$N" "$Num_Threads"
done

echo "Question 3 Experiment Completed"
