#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N       1000000
#define DEPTH   4        /* max task-spawn depth */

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

void merge_sort_omp(int *arr, int left, int right, int depth) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        if (depth < DEPTH) {
            #pragma omp task shared(arr)
            merge_sort_omp(arr, left, mid, depth + 1);

            #pragma omp task shared(arr)
            merge_sort_omp(arr, mid + 1, right, depth + 1);

            #pragma omp taskwait
        } else {
            merge_sort_omp(arr, left, mid, depth + 1);
            merge_sort_omp(arr, mid + 1, right, depth + 1);
        }
        merge(arr, left, mid, right);
    }
}

int is_sorted(int *arr, int n) {
    for (int i = 0; i < n - 1; i++)
        if (arr[i] > arr[i + 1]) return 0;
    return 1;
}

int main() {
    int *arr   = malloc(N * sizeof(int));
    int *copy  = malloc(N * sizeof(int));
    srand(42);
    for (int i = 0; i < N; i++) copy[i] = rand();

    printf("=== OpenMP Parallel Merge Sort ===\n");
    printf("Array size : %d\n", N);

    int thread_counts[] = {2, 4, 8};
    for (int t = 0; t < 3; t++) {
        /* restore original unsorted data */
        for (int i = 0; i < N; i++) arr[i] = copy[i];

        omp_set_num_threads(thread_counts[t]);
        double start = omp_get_wtime();

        #pragma omp parallel
        {
            #pragma omp single
            merge_sort_omp(arr, 0, N - 1, 0);
        }

        double end = omp_get_wtime();
        printf("Threads: %d | Time: %.4f sec | Sorted: %s\n",
               thread_counts[t], end - start,
               is_sorted(arr, N) ? "YES" : "NO");
    }

    free(arr);
    free(copy);
    return 0;
}