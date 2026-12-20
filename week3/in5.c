#include <stdio.h>

void show(int a[], int n)
{
    printf("sizeof a = %zu\n", sizeof a);
    for (int i = 0; i < n; i++)
        a[i] *= 2;
}

int main(void)
{
    int y[3] = {1, 2, 3};
    printf("sizeof y = %zu\n", sizeof y);
    show(y, 3);
    printf("%d %d %d\n", y[0], y[1], y[2]);
    return 0;
}