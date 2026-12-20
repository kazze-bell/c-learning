#include <stdio.h>

void change(int *q){*q = 99;}

int main(void)
{
    int x = 42;
    int *p = &x;
    change(p);
    printf("%d\n", x);
    return 0;
}