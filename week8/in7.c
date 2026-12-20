struct queue { struct node *front; struct node *back; };


void enqueue(struct queue *q, int v);
int dequeue(struct queue *q, int *out);
void destroy(struct queue *q);