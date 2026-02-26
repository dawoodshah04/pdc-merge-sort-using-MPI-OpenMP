# Parallel Merge Sort Project

This project implements a parallel merge sort algorithm using three different approaches: sequential, OpenMP, and MPI. Each implementation is designed to sort an array of integers and measure execution time for performance analysis.

## Project Structure

```
parallel-merge-sort
├── src
│   ├── sequential
│   │   └── merge_sort.c          # Sequential merge sort implementation
│   ├── openmp
│   │   └── merge_sort_omp.c      # Parallel merge sort using OpenMP
│   ├── mpi
│   │   └── merge_sort_mpi.c      # Distributed merge sort using MPI
│   └── utils
│       ├── timer.c               # Utility functions for timing
│       └── timer.h               # Header for timer utilities
├── include
│   ├── merge_sort.h              # Function prototypes for merge sort
│   └── utils.h                   # Header for utility functions
├── tests
│   ├── test_sequential.c         # Test cases for sequential implementation
│   ├── test_openmp.c             # Test cases for OpenMP implementation
│   └── test_mpi.c                # Test cases for MPI implementation
├── scripts
│   ├── run_sequential.sh          # Script to run sequential merge sort
│   ├── run_openmp.sh              # Script to run OpenMP merge sort
│   └── run_mpi.sh                 # Script to run MPI merge sort
├── results
│   └── performance_results.csv     # Performance analysis results
├── Makefile                       # Build instructions for the project
└── README.md                      # Project documentation
```

## Implementation Details

1. **Sequential Merge Sort**: 
   - Located in `src/sequential/merge_sort.c`.
   - Implements the standard recursive merge sort algorithm.
   - Measures execution time using a timer utility.

2. **OpenMP Merge Sort**: 
   - Located in `src/openmp/merge_sort_omp.c`.
   - Utilizes OpenMP directives to parallelize the sorting process.
   - Measures execution time with `omp_get_wtime()`.

3. **MPI Merge Sort**: 
   - Located in `src/mpi/merge_sort_mpi.c`.
   - Divides the array among multiple processes, sorts each chunk, and merges the results.
   - Uses MPI functions for communication and synchronization.

4. **Utility Functions**: 
   - Timing functions are implemented in `src/utils/timer.c` and declared in `src/utils/timer.h`.

5. **Testing**: 
   - Test cases for each implementation are provided in the `tests` directory to ensure correctness and performance.

6. **Scripts**: 
   - Shell scripts in the `scripts` directory automate the compilation and execution of each version of the merge sort.

7. **Performance Results**: 
   - Execution times and performance metrics are recorded in `results/performance_results.csv`.

## Setup Instructions

1. Clone the repository:
   ```
   git clone <repository-url>
   cd parallel-merge-sort
   ```

2. Build the project using the Makefile:
   ```
   make
   ```

3. Run the desired implementation using the provided scripts:
   - For sequential:
     ```
     ./scripts/run_sequential.sh
     ```
   - For OpenMP:
     ```
     ./scripts/run_openmp.sh
     ```
   - For MPI:
     ```
     mpirun -np <number_of_processes> ./scripts/run_mpi.sh
     ```

## Performance Analysis

The performance of each implementation will be analyzed based on execution time and speedup. Results will be stored in `results/performance_results.csv` for further examination.

## Conclusion

This project demonstrates the effectiveness of parallel algorithms in sorting large datasets and provides a comprehensive analysis of performance across different parallel computing paradigms.