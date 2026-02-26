#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

#define N 1000000

void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(int *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

/* Merge two sorted arrays a[0..n1-1] and b[0..n2-1] into a new allocation */
int *merge_sorted(int *a, int n1, int *b, int n2) {
    int *out = malloc((n1 + n2) * sizeof(int));
    int i = 0, j = 0, k = 0;
    while (i < n1 && j < n2)
        out[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n1) out[k++] = a[i++];
    while (j < n2) out[k++] = b[j++];
    return out;
}

int is_sorted(int *arr, int n) {
    for (int i = 0; i < n - 1; i++)
        if (arr[i] > arr[i + 1]) return 0;
    return 1;
}

int main(int argc, char **argv) {
    int rank, size;
    char processor_name[MPI_MAX_PROCESSOR_NAME];
    int name_len;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Get_processor_name(processor_name, &name_len);

    printf("Process %d of %d running on %s\n", rank, size, processor_name);
    fflush(stdout);

    int chunk = N / size;   /* each process handles this many elements */
    int *arr  = NULL;

    if (rank == 0) {
        arr = malloc(N * sizeof(int));
        srand(42);
        for (int i = 0; i < N; i++) arr[i] = rand();
    }

    double start = MPI_Wtime();

    /* --- distribute --- */
    int *local = malloc(chunk * sizeof(int));
    MPI_Scatter(arr, chunk, MPI_INT, local, chunk, MPI_INT, 0, MPI_COMM_WORLD);

    /* --- each process sorts its chunk --- */
    merge_sort(local, 0, chunk - 1);

    /* --- gather sorted chunks back to root --- */
    int *gathered = NULL;
    if (rank == 0) gathered = malloc(N * sizeof(int));
    MPI_Gather(local, chunk, MPI_INT, gathered, chunk, MPI_INT, 0, MPI_COMM_WORLD);

    /* --- root merges all sorted chunks pairwise --- */
    if (rank == 0) {
        int *sorted = malloc(chunk * sizeof(int));
        memcpy(sorted, gathered, chunk * sizeof(int));
        int cur_size = chunk;

        for (int i = 1; i < size; i++) {
            int *next   = gathered + i * chunk;
            int *merged = merge_sorted(sorted, cur_size, next, chunk);
            free(sorted);
            sorted   = merged;
            cur_size += chunk;
        }

        double end = MPI_Wtime();
        printf("\n=== MPI Merge Sort Results ===\n");
        printf("Array size : %d\n", N);
        printf("Processes  : %d\n", size);
        printf("Sorted     : %s\n", is_sorted(sorted, N) ? "YES" : "NO");
        printf("Time       : %.4f seconds\n", end - start);

        free(sorted);
        free(gathered);
        free(arr);
    }

    free(local);
    MPI_Finalize();
    return 0;
}