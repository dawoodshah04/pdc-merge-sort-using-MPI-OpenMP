#include <stdio.h>
#include <stdlib.h>
#include "merge_sort.h"
#include "utils.h"

void test_openmp_merge_sort() {
    int n = 100000; // Size of the array
    int *array = (int *)malloc(n * sizeof(int));
    
    // Fill the array with random integers
    for (int i = 0; i < n; i++) {
        array[i] = rand() % 1000;
    }

    // Measure execution time
    double start_time = omp_get_wtime();
    openmp_merge_sort(array, n); // Call the OpenMP merge sort function
    double end_time = omp_get_wtime();

    // Verify if the array is sorted
    for (int i = 1; i < n; i++) {
        if (array[i - 1] > array[i]) {
            printf("Array is not sorted!\n");
            free(array);
            return;
        }
    }

    printf("Array is sorted successfully!\n");
    printf("Execution time: %f seconds\n", end_time - start_time);

    free(array);
}

int main() {
    test_openmp_merge_sort();
    return 0;
}