#include <stdio.h>
#include <stdlib.h>
#include "merge_sort.h"

void test_sequential_merge_sort() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    int expected[] = {3, 9, 10, 27, 38, 43, 82};

    sequential_merge_sort(arr, n);

    for (int i = 0; i < n; i++) {
        if (arr[i] != expected[i]) {
            printf("Test failed: expected %d but got %d at index %d\n", expected[i], arr[i], i);
            return;
        }
    }
    printf("Test passed: Sequential merge sort is correct.\n");
}

int main() {
    test_sequential_merge_sort();
    return 0;
}