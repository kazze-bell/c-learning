#include <stdio.h>
#include <stdlib.h>

struct node {int value; struct node *next;};

struct node *create(int v);
struct node *insert_head(struct node *head, int v);
struct node *insert_tail(struct node *head, int v);
struct node *delete_node(struct node *head, int v);
void         print_list(struct node *head);
void         destroy(struct node *head);


int main(void){
    struct node *head = NULL;

    head = insert_head(head, 2);
    head = insert_head(head, 6);
    printf("阶段一\n");
    print_list(head);
    head = insert_tail(head, 8);
    printf("阶段二\n");
    print_list(head);
    head = insert_tail(head, 4);
    printf("阶段三\n");
    print_list(head);
    head = delete_node(head, 4);
    printf("阶段四\n");
    print_list(head);
    destroy(head);

    return 0;
}


struct node *create(int v){
    struct node *new = malloc(sizeof(struct node));

    if(new == NULL)
        return NULL;
    new-> value = v;
    new-> next = NULL;
    return new;
}


struct node *insert_head(struct node *head, int v){
    struct node *new = create(v);

    if(new == NULL)
        return head;
    new->next = head;
    return new;
}


struct node *insert_tail(struct node *head, int v){
    struct node *new = create(v);

    if(new == NULL)
        return head;
    if(head == NULL)
        return new;

    struct node *p = head;
    while(p->next != NULL)
        p = p->next;

    p->next = new;
    return head;
}



struct node *delete_node(struct node *head, int v){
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


void         print_list(struct node *head){
    struct node *p;

    for(p = head; p != NULL; p = p->next)
        printf("%d\n", p->value);
}


void         destroy(struct node *head){
    struct node *p = head;

    while(head != NULL){
        p = head->next;
        free(head);
        head = p;
    }
}