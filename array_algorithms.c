#include "array_algorithms.h"
#include <stdio.h>

int get_min_idx(int* arr, int size, int start_idx, int* out) {
    if (!arr || size <= 0 || !out || start_idx < 0 || start_idx >= size) {
        return 1;
    }

    int min_idx = start_idx;
    for (int i = start_idx; i < size; i++) {
        if (arr[i] < arr[min_idx]) {
            min_idx = i;
        }
    }

    *out = min_idx;
    return 0;
}

int swap_elems(int* arr, int size, int idx1, int idx2) {
    if (!arr || size <= 0 || idx1 < 0 || idx2 < 0 || idx1 >= size || idx2 >= size) {
        return 1;
    }

    int temp = arr[idx1];
    arr[idx1] = arr[idx2];
    arr[idx2] = temp;

    return 0;
}

int selection_sort(int* arr, int size) {
    if (!arr || size < 0) {
        return 1;
    }

    for (int i = 0; i < size - 1; i++) {
        int min_idx;
        if (get_min_idx(arr, size, i, &min_idx)) {
            puts("Couldn't get min index in array!");
            return 1;
        }

        if (swap_elems(arr, size, i, min_idx)) {
            puts("Couldn't swap array elements!");
            return 1;
        }
    }

    return 0;
}

int find_first_idx_le(int* arr, int size, int threshold, int* out) {
    if (!arr || size < 0 || !out) {
        return 1;
    }

    for (int i = 0; i < size; i++) {
        if (arr[i] <= threshold) {
            *out = i;
            return 0;
        }
    }

    *out = -1;
    return 0;
}

int print_array(int* arr, int n) {
    if (!arr || n < 0) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }

    return 0;
}

int binary_search_idx(int* arr, int size, int threshold, int* out_idx, int* out_count) {
    if (!arr || size < 0 || !out_idx || !out_count) {
        return 1;
    }

    int left = 0, right = size - 1;
    while (left < right) {
        int middle = (left + right) / 2;

        if (arr[middle] < threshold) {
            left = middle + 1;
        } else if (arr[middle] >= threshold) {
            right = middle;
        }
    }

    if (left == size - 1 && arr[left] < threshold) {
        *out_idx = size - 1;
        *out_count = size;
    } else if (left == 0 && size != 0 && arr[left] > threshold) {
        *out_idx = -1;
        *out_count = 0;
    } else {
        *out_idx = left - 1;
        *out_count = left;
    }

    return 0;
}
