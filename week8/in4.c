#include <stdio.h>
#include <stdlib.h>

struct node {              /* ← 别忘了这个 */
    int value;
    struct node *next;
};

/* 先声明后使用（或者把函数都写在 main 前面） */
struct node *create(int v);
struct node *insert_head(struct node *head, int v);
struct node *insert_tail(struct node *head, int v);
struct node *delete_node(struct node *head, int v);
void         print_list(struct node *head);
void         destroy(struct node *head);


int main(void)
{
    struct node *head = NULL;

    head = insert_head(head, 1);
    head = insert_head(head, 2);
    print_list(head);            /* 2 1 */

    head = insert_tail(head, 3);
    print_list(head);            /* 2 1 3 */

    head = delete_node(head, 2);
    print_list(head);            /* 1 3 */

    destroy(head);
    return 0;
}


struct node *create(int v){
    struct node *p = malloc(sizeof(struct node));

    if(p != NULL){
        p->value = v;
        p->next = NULL;
    }

    return p;
}

struct node *insert_head(struct node *head,int v){
    struct node *new = create(v);

    if (new == NULL)
        return head;    
    new->next = head;
    return new;
}

struct node *insert_tail(struct node *head,int v){
    struct node *p = create(v);
    if(p == NULL)
        return head;
    if(head == NULL)
        return p;

    struct node *q = head;
    while(q->next != NULL)
        q = q->next;
    q->next = p;
    
    return head; 
}

struct node *delete_node(struct node *head,int v){
    struct node *cur = head;
    struct node *prev = NULL;

    while(cur != NULL){
        if(cur->value == v){
            if(prev == NULL)
                head = head->next;
            else
                prev->next = cur->next;

            free(cur);
            return head;
        }
        prev = cur;
        cur = cur->next;
    }
    return head;
}

void print_list(struct node *head){
    struct node *p;

    for(p = head; p != NULL; p = p->next)
        printf("%d\n", p->value);
}

void destroy(struct node *head)/* free 整条链 */ {
    struct node *p ;     
    while (head != NULL) {
        p = head->next;       
        free(head);           
        head = p;             
    }
}