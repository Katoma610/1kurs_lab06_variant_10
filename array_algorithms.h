#ifndef ARRAY_ALGORITHMS_H
#define ARRAY_ALGORITHMS_H

int selection_sort(int* arr, int size);
int get_min_idx(int* arr, int size, int start_idx, int* out);
int swap_elems(int* arr, int size, int idx1, int idx2);
int find_first_idx_le(int* arr, int size, int threshold, int* out);
int binary_search_idx(int* arr, int size, int threshold, int* out_idx, int* out_count);

// Prepends each element with a space
int print_array(int* arr, int n);

#endif
