#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int is_sorted(int *arr, int n) {
    for (int i = 0; i < n - 1; i++)
        if (arr[i] > arr[i + 1]) return 0;
    return 1;
}

int main() {
    int *arr = malloc(N * sizeof(int));
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand();

    printf("=== Sequential Merge Sort ===\n");
    printf("Array size : %d\n", N);

    clock_t start = clock();
    merge_sort(arr, 0, N - 1);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Sorted     : %s\n", is_sorted(arr, N) ? "YES" : "NO");
    printf("Time       : %.4f seconds\n", time_taken);

    free(arr);
    return 0;
}