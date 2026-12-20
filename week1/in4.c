#include <stdio.h>

int main(void)
{
    int n = 28212;
    while (n > 0) { printf("%d ", n % 10); n /= 10; }
    return 0;
}