#include <stdio.h>
#include <stdlib.h>

struct node {int v; struct node *next;};

struct queue {
    struct node *front;
    struct node *back;
};

void enqueue(struct queue *q, int v);
int  dequeue(struct queue *q, int *out);   /* 成功 1，空 0 */
void destroy(struct queue *q);

void enqueue(struct queue *q, int v){
    struct node *new = malloc(sizeof *new);
    if (new == NULL) return;  
    new->v = v;
    new->next = NULL;

    if(q->front == NULL)
        q->front = q->back = new;
    else{
        q->back->next = new;
        q->back = new;}
}

int  dequeue(struct queue *q, int *out){
    struct node *p;
    if(q->front == NULL)
        return 0;
    else{
        *out = q->front->v;
        p = q->front->next;
        free(q->front);
        q->front = p;
            if(q->front == NULL)
                q->back = NULL;
        return 1;
    }
}

void destroy(struct queue *q){
    struct node *p;
    p = q->front;
    while(q->front != NULL){
        p =  q->front->next;
        free(q->front);
        q->front = p;
    } 
    q->front = NULL;
    q->back = NULL;
}

/*struct queue q = { NULL, NULL }; 初始化
enqueue 1、2、3 → dequeue 三次 → 打印 1 2 3（先进先出）
空队列 dequeue → 返回 0
最后 destroy(&q)*/

int main(void){
    struct queue q = { NULL, NULL };
    enqueue(&q,1);
    enqueue(&q,2);
    enqueue(&q,3);
    int v;
    dequeue(&q,&v);
    printf("%d\n", v);
    dequeue(&q,&v);
    printf("%d\n", v);
    dequeue(&q,&v);
    printf("%d\n", v);
    destroy(&q);
    printf("%s\n", q.front == NULL ? "empty" : "not empty");
    return 0;
}