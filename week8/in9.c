#include <stdio.h>

struct queue {int a[100];int head;int tail;int count;};

int  is_empty(const struct queue *q){
    if (q->count == 0)
        return 1;
    return 0;
}
int  is_full(const struct queue *q){
    if (q->count == 100)
        return 1;
    return 0;
}

void enqueue(struct queue *q, int v){
    if(is_full(q))
        return ;
    q->a[q->tail] = v;
    q->tail = (q->tail + 1) % 100; 
    q->count++;

}
int  dequeue(struct queue *q, int *out){
    if(is_empty(q)) 
        return 0;
    *out = q->a[q->head];
    q->head = (q->head + 1) % 100;
    q->count--;
    return 1;
}


/*定义 struct queue q;，并初始化 head = tail = count = 0
enqueue 1、2、3 → 再 dequeue 三次 → 打印出的顺序应是 1 2 3（先进先出）
队列为空时再 dequeue → 应返回 0
enqueue 到满（count == 100）→ is_full 应返回 1
环形验证：先 dequeue 几个、再 enqueue → 看 tail 是否从 99 绕回 0 */


int main(void){
    struct queue q;
    q.head = q.tail = q.count = 0;
    enqueue(&q,1);
    enqueue(&q,2);
    enqueue(&q,3);
    int v = 0;
    dequeue(&q,&v);
    printf("%d\n", v);
    dequeue(&q,&v);
    printf("%d\n", v);
    dequeue(&q,&v);
    printf("%d\n", v);

    if(dequeue(&q,&v))
        printf("dequeue: %d\n", v);
    else
        printf("空集\n");

    while(!is_full(&q))
        enqueue(&q,v++);
    printf("%d\n", q.tail);
}