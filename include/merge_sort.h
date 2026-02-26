#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <stdlib.h>

// Shared merge function
void merge(int *array, int left, int mid, int right);

// Sequential merge sort
void merge_sort(int *array, int left, int right);

// OpenMP merge sort
void merge_sort_omp(int *array, int left, int right, int depth);

// Utility
int is_sorted(int *array, int n);

#endif // MERGE_SORT_H