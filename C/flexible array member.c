#include <stdio.h>
#include <stdlib.h>

struct my_struct {
    int length;
    double data[]; // Flexible array member
};

int main() {
    int i;
    int array_size = 5; // Size of the array to be determined at runtime
    // Allocate memory for the structure and its flexible array member
    struct my_struct* example = malloc(sizeof(struct my_struct) + array_size * sizeof(double));

    example->length = array_size;
    for (i = 0; i < array_size; i++) {
        example->data[i] = i * 2.0; // Initialize array elements
    }

    for (i = 0; i < array_size; i++) {
        printf("data[%d] = %.2f\n", i, example->data[i]);
    }

    free(example); // Don't forget to free the allocated memory
    return 0;
}
