struct node *create(int v)/* 造一个节点 */{
    struct node *p = malloc(sizeof(struct node));
    
    if(p != NULL){
        p->value = v;
    p->next = NULL;
    }
    return p;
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
'''
struct node *delete_node(struct node *head, int v)
{
    struct node *cur  = head;
    struct node *prev = NULL;

    while (cur != NULL && cur->value != v) {   /* ① 边找边推进 */
        prev = cur;
        cur  = cur->next;
    }

    if (cur == NULL)                            /* ② 走完也没找到 */
        return head;

    if (prev == NULL)                           /* ③ 删的是第一个 */
        head = head->next;
    else                                        /* ④ 删中间或末尾 */
        prev->next = cur->next;

    free(cur);                                  /* ⑤ 断链后再释放 */
    return head;
}
'''

void print_list(struct node *head);/* 打印全部数值 */{
    struct node *p;
    for(p = head; p != NULL; p = p->next){
        printf("%d\n", p->value);
    }
}

void destroy(struct node *head)/* free 整条链 */{
    struct node *p ;     
    while (head != NULL) {
        p = head->next;       
        free(head);           
        head = p;             
    }
}