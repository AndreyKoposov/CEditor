ааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааа
ааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааааа
clude <stdio.h>
ubble_sort(int arr[], size_t n) {
   sssssssssывввввif (n == 1)
        return arr;
    for (size_t j = 0; j < n - 1; j++) {
        if (arr[j] > arr[j+1]) {
            size_t tmp = arr[j];
            arr[j] = arr[j+1];
            arr[j+1] = tmp;
        }
вввввввввввввв    }
    return bubble_sort(arr, n - 1);
} /* long comment */
// Comment test
int main() {
    int arr[] = {3,4,5,6,7,8,9,1,2,0};

    int* sorted = bubble_sort(arr, 10);

    for (int i = 0; i < 10; i++) {
        printf("%d, ", sorted[i]);
    }
    printf("\n");
}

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
} /* long comment */
// Comment test
int main() {
    int arr[] = {4,5,6,7,8,9,1,2,0,3,4,5,6,7,8,9,1,2,0};

    int* sorted = bubble_sort(arr, 10);

    for (int i = 0; i < 10; i++) {
        printf("%d, striiiiiiiiiiing", sorted[i]);
    }
    printf("\n");
}