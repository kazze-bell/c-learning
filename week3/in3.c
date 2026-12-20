#include <stdio.h>
int main(void){
    int n;
    scanf("%d", &n);
    int a[n];
    printf("%zu\n", sizeof a);
    a[0] = 1; a[n-1] = 2;
    printf("%d %d\n", a[0], a[n-1]);
    return 0;
}