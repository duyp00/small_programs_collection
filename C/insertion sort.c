#include <stdio.h>

// Function to perform the insertion sort
void insertionSort(int arr[], int n) {
    int i, key;
    for (i = 1; i < n; i++) {
        key = arr[i]; // Take the current element
        // Move elements of arr[0..i-1] that are greater than key to one position ahead of their current position
        while (i >= 1 && arr[i-1] > key) {
            arr[i] = arr[i-1];
            i = i - 1;
        }
        arr[i] = key;
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Driver code
int main() {
    int arr[] = {13, 77, 49, 35, 61, 48, 73, 23, 95, 3, 89, 37, 57, 99, 17, 32, 94, 28, 15, 55, 7, 51, 88, 97, 62};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    insertionSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}
