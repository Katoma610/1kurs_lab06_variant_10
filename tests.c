/*
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -g tests.c array_algorithms.c -o lab06_tests.exe
*/
#include "tests.h"
#include "array_algorithms.h"
#include <assert.h>
#include <stdio.h>

void assert_arrays_equal(int* arr1, int size1, int* arr2, int size2) {
    assert(size1 == size2 && arr1 && arr2);
    for (int i = 0; i < size1; i++) {
        assert(arr1[i] == arr2[i]);
    }
}

void test_array_algorithms(void) {
    int idx;

    /* get_min_idx: minimum at the beginning */
    int min_arr[] = { 3, 1, 4, 1, 5 };
    assert(get_min_idx(min_arr, 5, 0, &idx) == 0);
    assert(idx == 1);

    /* get_min_idx: search from the middle */
    assert(get_min_idx(min_arr, 5, 2, &idx) == 0);
    assert(idx == 3);

    /* get_min_idx: search from the last element */
    assert(get_min_idx(min_arr, 5, 4, &idx) == 0);
    assert(idx == 4);

    /* get_min_idx: invalid array, size or output pointer */
    assert(get_min_idx(NULL, 5, 0, &idx) == 1);
    assert(get_min_idx(min_arr, 0, 0, &idx) == 1);
    assert(get_min_idx(min_arr, 5, 0, NULL) == 1);

    /* get_min_idx: start_idx out of range */
    assert(get_min_idx(min_arr, 5, -1, &idx) == 1);
    assert(get_min_idx(min_arr, 5, 5, &idx) == 1);

    /* swap_elems: regular swap */
    int swap_arr[] = { 10, 20, 30 };
    int swap_expected[] = { 30, 20, 10 };
    assert(swap_elems(swap_arr, 3, 0, 2) == 0);
    assert_arrays_equal(swap_arr, 3, swap_expected, 3);

    /* swap_elems: same index */
    assert(swap_elems(swap_arr, 3, 1, 1) == 0);
    assert_arrays_equal(swap_arr, 3, swap_expected, 3);

    /* swap_elems: index out of range */
    int swap_unchanged[] = { 10, 20, 30 };
    int swap_unchanged_expected[] = { 10, 20, 30 };
    assert(swap_elems(swap_unchanged, 3, -1, 1) == 1);
    assert(swap_elems(swap_unchanged, 3, 0, 3) == 1);
    assert_arrays_equal(swap_unchanged, 3, swap_unchanged_expected, 3);

    /* swap_elems: invalid array or size */
    assert(swap_elems(NULL, 3, 0, 1) == 1);
    assert(swap_elems(swap_unchanged, 0, 0, 0) == 1);

    /* selection_sort: reversed array */
    int reversed[] = { 5, 4, 3, 2, 1 };
    int ascending[] = { 1, 2, 3, 4, 5 };
    assert(selection_sort(reversed, 5) == 0);
    assert_arrays_equal(reversed, 5, ascending, 5);

    /* selection_sort: duplicates */
    int duplicates[] = { 3, 1, 3, 1, 2 };
    int duplicates_expected[] = { 1, 1, 2, 3, 3 };
    assert(selection_sort(duplicates, 5) == 0);
    assert_arrays_equal(duplicates, 5, duplicates_expected, 5);

    /* selection_sort: already sorted array */
    int sorted[] = { 1, 2, 3, 4, 5 };
    assert(selection_sort(sorted, 5) == 0);
    assert_arrays_equal(sorted, 5, ascending, 5);

    /* selection_sort: empty and single-element arrays */
    int empty[] = { 42 };
    int single[] = { 7 };
    assert(selection_sort(empty, 0) == 0);
    assert(empty[0] == 42);
    assert(selection_sort(single, 1) == 0);
    assert(single[0] == 7);

    /* selection_sort: invalid arguments */
    assert(selection_sort(NULL, 5) == 1);
    assert(selection_sort(ascending, -1) == 1);

    /* find_first_idx_le: first element equals threshold (<=) */
    int search_arr[] = { 5, 1, 4, 1, 5 };
    assert(find_first_idx_le(search_arr, 5, 5, &idx) == 0);
    assert(idx == 0);

    /* find_first_idx_le: first matching element in the middle */
    int middle_arr[] = { 9, 8, 3, 2 };
    assert(find_first_idx_le(middle_arr, 4, 3, &idx) == 0);
    assert(idx == 2);

    /* find_first_idx_le: first occurrence among duplicates */
    int duplicates_arr[] = { 4, 2, 2, 1 };
    assert(find_first_idx_le(duplicates_arr, 4, 2, &idx) == 0);
    assert(idx == 1);

    /* find_first_idx_le: no element not exceeding threshold */
    assert(find_first_idx_le(search_arr, 5, 0, &idx) == 0);
    assert(idx == -1);

    /* find_first_idx_le: empty array, invalid array, size or out pointer */
    assert(find_first_idx_le(search_arr, 0, 5, &idx) == 0);
    assert(idx == -1);
    assert(find_first_idx_le(NULL, 5, 5, &idx) == 1);
    assert(find_first_idx_le(search_arr, -1, 5, &idx) == 1);
    assert(find_first_idx_le(search_arr, 5, 5, NULL) == 1);

    /* binary_search_idx: all elements are deficient */
    int all_deficient[] = { 1, 2, 3 };
    int bin_idx, bin_count;
    assert(binary_search_idx(all_deficient, 3, 10, &bin_idx, &bin_count) == 0);
    assert(bin_idx == 2);
    assert(bin_count == 3);

    /* binary_search_idx: no deficient elements */
    int none_deficient[] = { 5, 6, 7 };
    assert(binary_search_idx(none_deficient, 3, 5, &bin_idx, &bin_count) == 0);
    assert(bin_idx == -1);
    assert(bin_count == 0);

    /* binary_search_idx: threshold in the middle */
    int sorted_mixed[] = { 1, 3, 5, 7 };
    assert(binary_search_idx(sorted_mixed, 4, 5, &bin_idx, &bin_count) == 0);
    assert(bin_idx == 1);
    assert(bin_count == 2);

    /* binary_search_idx: duplicates equal to threshold */
    int threshold_duplicates[] = { 1, 5, 5, 5, 9 };
    assert(binary_search_idx(threshold_duplicates, 5, 5, &bin_idx, &bin_count) == 0);
    assert(bin_idx == 0);
    assert(bin_count == 1);

    /* binary_search_idx: empty array and invalid arguments */
    assert(binary_search_idx(all_deficient, 0, 5, &bin_idx, &bin_count) == 0);
    assert(bin_idx == -1);
    assert(bin_count == 0);
    assert(binary_search_idx(NULL, 3, 5, &bin_idx, &bin_count) == 1);
    assert(binary_search_idx(all_deficient, 3, 5, NULL, &bin_count) == 1);
    assert(binary_search_idx(all_deficient, 3, 5, &bin_idx, NULL) == 1);
}

void run_tests(void) {
    test_array_algorithms();
}

int main(void) {
    run_tests();
    puts("All tests passing.");
    return 0;
}
