#define HEAP_SIZE [64*1024]

struct block{
    size_t size;
    struct block *next;
}

static char heap[HEAP_SIZE];
static struct block *freelist() = NULL;

int main(void){

}

void heap_init(void){
    freelist = (struct block *)heap;
    
    freelist->size = sizeof(heap) - sizeof(struct block);
    freelist->next = NULL;
}    
    
void *my_malloc(size_t n){
    n = (n + 7) / 8 * 8;
    struct block *p = freelist;
    struct block *prev = NULL;

    while(p != NULL && p->size < n){
        prev = p;
        p = p->next;
    }

    if(p == NULL)
        return NULL;

    if(p->size >= n + sizeof(struct block)){
        struct block *rest = (struct block *)((char *)(p + 1) + n);
        rest->size = p->size -n -sizeof(struct block);
        rest->next = p->next;
        p->size = n;

        if(prev == NULL)
            freelist = rest;
        else
            prev->next = rest;

    }else{
        if(prev == NULL)
            freelist = p->next;
        else
            prev->next = p->next; 
    }

    return (void *)(p + 1);
}



void my_free(void *p){
    if(p == NULL)
        return;

    struct block *b = (struct block *)((char *)p - sizeof(struct block));
    b->next = freelist;
    freelist = b;
}