#include <stdio.h>
#include <stdlib.h>

struct node {int value; struct node *next;};

struct node *create(int v){
    struct node *new = malloc(sizeof(struct node));

    if(new == NULL)
        return NULL;
    new-> value = v;
    new-> next = NULL;
    return new;
}

struct node *push(struct node *top, int v){
    struct node *new = create(v);

    if(new == NULL)
        return top;
    new->next = top;
    return new;
}

struct node *pop(struct node *top, int *out){
    struct node *p;

    if(top == NULL)
        return NULL;

    p = top->next;
    *out = top->value; 
    free(top);
    return p;
}

void destroy(struct node *top){
    struct node *p;

    while(top != NULL){
        p = top->next;
        free(top);
        top = p;
    }
}

int main(void)
{
    struct node *top = NULL;
    int v;

    top = push(top, 1);
    top = push(top, 2);
    top = push(top, 3);

    while (top != NULL) {
        top = pop(top, &v);
        printf("%d\n", v);      /* 应该输出 3 2 1 */
    }

    top = push(top, 7);
    top = push(top, 8);
    destroy(top);               /* 测 destroy */

    return 0;
}