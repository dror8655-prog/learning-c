#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* Basic queue of ints (FIFO), linked-list based. */
typedef struct QueueNode {
    int value;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;   /* dequeue from here */
    QueueNode *tail;   /* enqueue here */
    int size;
} Queue;

void queue_init(Queue *q);
bool queue_enqueue(Queue *q, int value);     /* false if out of memory */
bool queue_dequeue(Queue *q, int *out);      /* false if empty */
bool queue_peek(const Queue *q, int *out);   /* false if empty */
bool queue_is_empty(const Queue *q);
void queue_clear(Queue *q);                  /* frees all nodes */

#endif
