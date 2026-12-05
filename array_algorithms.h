#ifndef ARRAY_ALGORITHMS_H
#define ARRAY_ALGORITHMS_H

int selection_sort(int* arr, int size);
int get_min_idx(int* arr, int size, int start_idx, int* out);
int swap_elems(int* arr, int size, int idx1, int idx2);
int linear_search_idx(int* arr, int size, int target, int* out);

#endif
