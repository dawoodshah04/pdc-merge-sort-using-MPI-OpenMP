#!/bin/bash

# This script automates the execution of the MPI merge sort program.

# Compile the MPI merge sort program
mpicc -o mpi_merge_sort src/mpi/merge_sort_mpi.c src/utils/timer.c -I include

# Run the MPI merge sort program with a specified number of processes
mpirun -np 4 ./mpi_merge_sort input_data.txt output_data.txt

# Note: Adjust the number of processes (-np) as needed and ensure input_data.txt exists.