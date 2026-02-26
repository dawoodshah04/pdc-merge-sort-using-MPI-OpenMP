#!/bin/bash

# Compile the sequential merge sort program
gcc -o merge_sort_sequential src/sequential/merge_sort.c src/utils/timer.c -I include

# Run the sequential merge sort program and measure execution time
./merge_sort_sequential

# Clean up the executable
rm merge_sort_sequential