#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "merge_sort.h"
#include "utils.h"

void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void merge_sort(int *array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(array, left, mid);
        merge_sort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

int main(int argc, char *argv[]) {
    int rank, size;
    int *array = NULL;
    int n;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        // Read input data
        printf("Enter the number of elements: ");
        scanf("%d", &n);
        array = (int *)malloc(n * sizeof(int));
        printf("Enter the elements:\n");
        for (int i = 0; i < n; i++) {
            scanf("%d", &array[i]);
        }
    }

    // Broadcast the size of the array to all processes
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Allocate memory for each process
    int local_n = n / size;
    int *local_array = (int *)malloc(local_n * sizeof(int));

    // Scatter the array to all processes
    MPI_Scatter(array, local_n, MPI_INT, local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Sort the local array
    merge_sort(local_array, 0, local_n - 1);

    // Gather the sorted arrays back to the root process
    MPI_Gather(local_array, local_n, MPI_INT, array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Merge the sorted arrays at the root process
    if (rank == 0) {
        // Final merge
        merge_sort(array, 0, n - 1);
        printf("Sorted array:\n");
        for (int i = 0; i < n; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
        free(array);
    }

    free(local_array);
    MPI_Finalize();
    return 0;
}