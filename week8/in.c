#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

struct node *make_node(int v);
void print_list(struct node *head);
void free_list(struct node *head);
struct node *find_node(struct node *head, int v);
struct node *delete_node(struct node *head, int v);

int main(void)
{
    struct node *first = NULL;
    int v;

    while (scanf("%d", &v) == 1 && v != 0) {
        struct node *new_node = make_node(v);
        if(new_node == NULL){
            printf("out of memory\n");
            break;
        }
        new_node->next = first;
        first = new_node;
    }
    print_list(first);

    struct node *p = find_node(first, 2);
    if (p != NULL)
        printf("found %d\n", p->value);

    first = delete_node(first, 2);        
    print_list(first);

    free_list(first);
    return 0;
}

struct node *make_node(int v)
{
    struct node *n = malloc(sizeof * n);
    if(n == NULL)
        return NULL;

    n->value = v;
    n->next = NULL;
    return n;
}

void print_list(struct node *head){
    struct node *p;

    for(p = head; p != NULL; p = p->next)
        printf("%d\n",p->value);
}

void free_list(struct node *head){
    struct node *p;
    while(head != NULL){
        p = head->next;
        free(head);
        head = p;
    } 
}

struct node *find_node(struct node *head, int v){
    struct node *p;

    for(p = head; p != NULL;p = p->next){
        if(p->value == v)
            return p;
    }
    return NULL;
}

struct node *delete_node(struct node *head, int v)
{
    struct node *cur  = head;
    struct node *prev = NULL;

    while (cur != NULL) {
        if (cur->value == v) {
            if (prev == NULL)
                head = head->next;      
            else
                prev->next = cur->next;    

            free(cur);
            return head;
        }
        prev = cur;                 
        cur  = cur->next;
    }
    return head;              
}