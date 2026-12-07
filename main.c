/*
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -g main.c array_algorithms.c -o lab06.exe
*/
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
    printf("Enter %d leftovers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1 || arr[i] < 0) {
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

    int is_sorted = 1;
    if (selection_sort(arr, n)) {
        puts("Sorting failed.");
        is_sorted = 0;
    } else {
        printf("Sorted array:");
        print_array(arr, n);
        putchar('\n');
    }

    int last_def_idx, def_count;
    if (!is_sorted) {
        puts("Cannot binary search unsorted array.");
    } else if (binary_search_idx(arr, n, k, &last_def_idx, &def_count) != 0) {
        puts("Binary search failed.");
    } else if (def_count == n) {
        printf("All %d leftovers are deficient.\n", n);
    } else if (def_count == 0) {
        puts("None are deficient.");
    } else {
        printf("Last deficient leftover: arr[%d] = %d, number of deficient leftovers: %d\n",
               last_def_idx, arr[last_def_idx], def_count);
    }

    return 0;
}
