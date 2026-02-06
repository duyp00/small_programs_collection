#include <stdio.h>
main() {
	int arr[] = {1,2,3,4,5};

	printf("%p, %p\n", arr, &arr); // arr+N and &arr[N] are just one thing, by definition
	// here value of arr and &arr are the same because the 5 contiguous memory blocks for 5 integers are treated as one single block. the address
	// of this single block is &arr, it is assigned the address of the very first (left-most??), smallest memory block inside this single larger block.
	// the smallest memory block size that still have an address is 1 byte (8-bit blocks in 1-byte block probably don't have an address), so both the value of
	// arr and &arr share the same address that is the address of the first 1 byte memory block (which being covered inside the larger block in consideration)
	
	// pointer arithmetic: +1 on pointer increment by size of data type (C only has custom struct, primitives...) that the pointer points to, so result can vary:
	printf("%p, %p\n", arr+1, (&arr)+1); //arr is pointer of int type (increment by 4), &arr is the address of type of 5-integer object
	// the memory block size that 1 arr occupies = 1*(5*4) = 20 (1 int occupies 4 bytes of memory).
	// address is expressed in hexadecimal base, so 20 is converted to hex then added to &arr, hence produce weird result of (&arr)+1 at first glance

}
