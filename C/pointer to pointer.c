#include <stdio.h>
main() {
    int c=1, *p1, **p2;
    p1 = &c; p2 = &p1;
    printf("c=1\n *p1 = %d, **p2 = %d\n", *p1, **p2);
    *p1 = 2;
    printf("*p1=2\n **p2 = %d, c = %d\n", **p2, c);
    **p2 = 3;
    printf("**p2=3\n c = %d, *p1 = %d\n", c, *p1);

    printf("c = *p1 = **p2\n &c = p1 = *p2\n &p1 = p2\n");
    printf("&c = %p\n p1 = %p\n *p2 = %p\n", &c, p1, *p2);
    printf("&p1 = %p\n p2 = %p\n", &p1, p2);
    printf("address of p2 &p2 = %p\n", &p2);
}
