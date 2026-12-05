#include "array_algorithms.h"
#include <stdio.h>

int main(void) {
    int n, k;

    printf("Enter number of leftovers N and shortage threshold K: ");
    if (scanf("%d %d", &n, &k) != 2) {
        printf("Invalid input!\n");
        return 1;
    }

    if (!(1 <= n && n <= 100)) {
        printf("N must be 1 <= N <= 100!\n");
        return 1;
    }

    if (!(k >= 0)) {
        printf("K must be >= 0!\n");
        return 1;
    }

    int arr[n];
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            puts("Invalid array input!");
            return 1;
        }
    }

    int first_le_idx;
    if (find_first_idx_le(arr, n, k, &first_le_idx) != 0) {
        puts("Search failed.");
    } else if (first_le_idx == -1) {
        puts("No valid element found.");
    } else {
        printf("First leftover less or equal to K: arr[%d] = %d\n", first_le_idx, arr[first_le_idx]);
    }

    if (selection_sort(arr, n)) {
        puts("Sorting failed.");
    } else {
        printf("Sorted array:");
        print_array(arr, n);
        putchar('\n');
    }

    return 0;
}
