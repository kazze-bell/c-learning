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
    printf("头插后: ");
    print_list(head);

    head = insert_tail(head, 3);
    printf("尾插 3: ");
    print_list(head);

    head = delete_node(head, 2);
    printf("删 2 后: ");
    print_list(head);

    destroy(head);
    return 0;
}

struct node *create(int v)/* 造一个节点 */{
    struct node *n = malloc(sizeof * n);
    if(n == NULL)
        return NULL;

    n->value = v;
    n->next = NULL;
    return n;
}

struct node *insert_head(struct node *head, int v)/* 头插，返回新头 */{
    struct node *new = create(v);
    if (new == NULL)
        return head;  
    new->next = head;
    
    return new;
}

struct node *insert_tail(struct node *head, int v)/* 尾插，返回新头 */{
    struct node *new = create(v);
    if (new == NULL)
        return head;

    if (head == NULL)
        return new;           /* 空链表：它就是头 */

    struct node *p = head;
    while (p->next != NULL)     /* ① 走到最后一个 */
        p = p->next;

    p->next = new;          /* ② 把 new 接上去 */

    return head;               /* 头没变 */
}

struct node *delete_node(struct node *head, int v)/* 删第一个匹配 */{
    struct node *cur,*prev = NULL;
    cur = head;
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

void print_list(struct node *head)/* 打印全部数值 */ {
    struct node *p;
    for(p = head; p != NULL; p = p->next){
        printf("%d\n", p->value);
    }
}

void destroy(struct node *head)/* free 整条链 */ {
    struct node *p = head;     
    while (head != NULL) {
        p = head->next;       
        free(head);           
        head = p;             
    }
}