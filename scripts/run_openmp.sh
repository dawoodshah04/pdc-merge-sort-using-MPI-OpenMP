#!/bin/bash

# Script to run the OpenMP version of Merge Sort

# Compile the OpenMP merge sort program
gcc -fopenmp -o merge_sort_omp ../src/openmp/merge_sort_omp.c ../src/utils/timer.c -I../include

# Run the OpenMP merge sort program with different thread counts
for threads in 1 2 4 8 16; do
    echo "Running OpenMP Merge Sort with $threads threads..."
    OMP_NUM_THREADS=$threads ./merge_sort_omp
done