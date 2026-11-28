#include <stdio.h>

int main(void) {
    int n, k;

    printf("Enter number of leftovers N and shortage threshold K: ");
    if (scanf("%d %d", &n, &n) != 2) {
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
        scanf("%d", &arr[i]);
    }

    return 0;
}
