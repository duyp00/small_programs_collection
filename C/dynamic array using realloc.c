#include <stdio.h>
//#include <stdlib.h>

int main() {

    // address of the block created hold by this pointer
    int *ptr, size, index;
	printf("enter size: "); scanf("%d", &size);

    //  Memory allocates dynamically using malloc()
    ptr = malloc(size * sizeof(int));

    if (ptr == NULL) {
        printf("failed to allocate");
        exit(1);
    }
    else {
        printf("successfully allocated using malloc. Now insert value:\n");

        // inserting elements
        for (int i = 0; i < size; ++i) scanf("%d", &ptr[i]);

        printf("address of 1st element = %p\nindex = ", ptr);
        scanf("%d", &index);
        printf("element = %d\n", ptr[index]);

        //printf("\n");

        printf("enter new size: "); scanf("%d", &size);
        //printf("%lu\n", sizeof(ptr));
        realloc(ptr, size * sizeof(int)); // or *temp = realloc(ptr, size * sizeof(int)) for better handling if reallocation fails
        if (ptr == NULL) {
            printf("re-allocation failed");
            exit(1);
        }
        else {
            printf("successfully re-allocated using realloc. Now insert value:\n");

            // inserting new elements
            for (int i = 0; i < size; ++i) scanf("%d", &ptr[i]);

            printf("address of 1st element = %p\nindex = ", ptr);
            scanf("%d", &index);
            printf("element = %d\n", ptr[index]);

        }
    }

}
