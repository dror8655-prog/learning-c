#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

typedef struct QueueNode {
    int value;
    struct QueueNode *next;   /* node behind this one, NULL at the end */
} QueueNode;

struct Queue {
    QueueNode *head;   /* beginning: next to be dequeued; NULL when empty */
    QueueNode *tail;   /* end: last enqueued; NULL when empty */
    int size;
};

static void fatal(const char *msg) {
    fprintf(stderr, "queue error: %s\n", msg);
    exit(1);
}

Queue *CreateQueue(void) {
    Queue *Q = malloc(sizeof *Q);
    if (!Q) return NULL;
    Q->head = Q->tail = NULL;
    Q->size = 0;
    return Q;
}

void Enqueue(int x, Queue *Q) {
    QueueNode *n = malloc(sizeof *n);
    if (!n) fatal("out of memory");
    n->value = x;
    n->next = NULL;
    if (Q->tail) Q->tail->next = n;
    else Q->head = n;
    Q->tail = n;
    Q->size++;
}

int Front(const Queue *Q) {
    if (!Q->head) fatal("Front on empty queue");
    return Q->head->value;
}

int Dequeue(Queue *Q) {
    if (!Q->head) fatal("Dequeue on empty queue");
    QueueNode *n = Q->head;
    int x = n->value;
    Q->head = n->next;
    if (!Q->head) Q->tail = NULL;
    free(n);
    Q->size--;
    return x;
}

bool QueueIsEmpty(const Queue *Q) {
    return Q->head == NULL;
}

int QueueSize(const Queue *Q) {
    return Q->size;
}

void DestroyQueue(Queue *Q) {
    if (!Q) return;
    while (Q->head) Dequeue(Q);
    free(Q);
}
