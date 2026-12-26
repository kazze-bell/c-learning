#include <stdio.h>
#include <stdlib.h>   

#define HEAP_SIZE (64 * 1024)

void *my_malloc(size_t n);
void  my_free(void *p);
void heap_init(void);

struct block {
    size_t size;          /* 这一块多大（字节） */       /* 8 字节整数 —— 数据区多大 */
    struct block *next;   /* free-list 里的下一块 */    /* 8 字节指针 —— 链表的下一个 */
};

static char heap[HEAP_SIZE];
static struct block *freelist = NULL;   /*freelist 是 free-list 的头指针：它指向第一个空闲块*/

int main(void){
    heap_init();
    void *a = my_malloc(16);
    void *b = my_malloc(16);
    printf("%ld\n", (char*)b - (char*)a);

    *(int*)a = 24;
    *(int*)b = 32;
    printf("%d\n", *(int*)a);
    printf("%d\n", *(int*)b);

    my_free(a);
    void *c = my_malloc(16);
    printf("%p %p\n", a, c);
    printf("%d\n", c == a); 
    /*  a 还能比较、能打印（它的值还在）—— 只是不能解引用（*a、读/写那块内存   就是 use-after-free）。
        my_free(a) 是把 a 的值传给函数 —— a 自己（变量）不会被改。 所以 c == a 能正常工作。*/

    int v = 0;
    while(my_malloc(16))
        v++;
    printf("%d\n", v);

    return 0;
}
   /*void *a = my_malloc(16); void *b = my_malloc(16);
打印两个地址 → 应该差 32（16 数据 + 16 header）
往 a、b 里写不同的值 → 确认不重叠
my_free(a); → 再 my_malloc(16) → 应该拿回同一个地址
一直 my_malloc(16) 直到返回 NULL（看第一个 NULL 是第几次）*/


void heap_init(void)
{
    freelist = (struct block *)heap;    /*需要转换类型 ✓：freelist 是 struct block *，而 heap（数组名）是
                                         char *，两边类型不一致，所以必须加 (struct block *) 才能赋值。*/   

    freelist->size = sizeof(heap) - sizeof(struct block);   /* 填 */
    freelist->next = NULL;
}


void *my_malloc(size_t n){
    n = (n+7) / 8 * 8;
    struct block *p = freelist;     /* p是待分配空间在这时 */
    struct block *prev = NULL;
    while(p != NULL && p->size < n){
        prev = p;
        p = p->next;
        }
    
    if(p == NULL)   
        return NULL;

    if (p->size >= n + sizeof(struct block)) {      /* 够切 */
        struct block *rest = (struct block *)((char *)(p + 1) + n);
        rest->size   = p->size - n - sizeof(struct block);
        rest->next   = p->next ;
        p->size      = n ;

        if (prev == NULL)              
            freelist = rest;
        else
            prev->next = rest;          /*可分配空间的链由 prev 接上，p 被分配出去*/
    }
    else{                                       /* 不够切 */
        if(prev == NULL)    
            freelist = p->next;

        else    
            prev->next = p->next;
    }
    return (void *)(p + 1);     
}

void my_free(void *p)
{
    if (p == NULL) return;

    struct block *b = (struct block *)((char*)p -sizeof(struct block));  /* 从 p 退回 header，数据区和头都还 */
    b->next = freelist;     /*  后续待分配空间指向转给b->next  */
    freelist = b;           /*  b回归可分配空间  */
}