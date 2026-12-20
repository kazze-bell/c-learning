#include <stdio.h>

struct stack { int a[100]; int top; };
void push(struct stack *p, int v);
int  pop(struct stack *p, int *out);
int  is_empty(const struct stack *s);
int  is_full(const struct stack *s);

int main(void){
    struct stack s;
    s.top = -1; 
    push(&s,1);
    push(&s,2);
    push(&s,3);

    int v = 0;
    pop(&s,&v);
    printf("%d\n", v);
    pop(&s,&v);
    printf("%d\n", v);
    pop(&s,&v);
    printf("%d\n", v);
    if (pop(&s, &v))
        printf("pop: %d\n", v);     /* pop 成功 → 条件为真 */
    else
        printf("栈空\n"); 

    while(!is_full(&s))
        push(&s,v++);
    printf("%d\n", v);                  
    printf("top after  = %d\n", s.top); 
    push(&s, 999);                        
    printf("top after  = %d\n", s.top); 

    return 0;
}

void push(struct stack *p, int v)
{
    if (is_full(p))          /* ① 满了？ */
        return;
    p->top++;              /* ② top 加 1 */
    p->a[p->top] = v;              /* ③ 存进数组 */
}

int pop(struct stack *p, int *out)
{
    if (is_empty(p))          /* ④ 空了？ */
        return 0;
    *out = p->a[p->top--];       /* ⑤ 取值 */
    return 1;
}

int is_empty(const struct stack *s)
{
    return s->top == -1;
}

int is_full(const struct stack *s)
{
    return s->top == 99;
}