#include <stdio.h>


int* bubble_sort(int arr[], size_t n) {
    if (n == 1)
        return arr;
    for (size_t j = 0; j < n - 1; j++) {
        if (arr[j] > arr[j+1]) {
            size_t tmp = arr[j];
            arr[j] = arr[j+1];
            arr[j+1] = tmp;
        }
    }
    return bubble_sort(arr, n - 1);
}

int main(int* argc, char* argv[]) {
    int arr[] = {3,4,5,6,7,8,9,1,2,0,3,4,5,6,7,8,9,1,2,0,3,4,5,6,7,8,9,1,2,0,3,4,5,6,7,8,9,1,2,0,3,4,5,6,7,8,9,1,2,0};
    arr->v;
    int* sorted = bubble_sort(arr, 10);

    for (int i = 0; i < 10; i++) {
        printf("%d, Looooooooooooooooooooong striiiiiiiiiiiiiiiiiiiiiiiing", sorted[i]);
    }
    printf("\n");
}