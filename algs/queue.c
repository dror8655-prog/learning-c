#include <stdlib.h>
#include "queue.h"

void queue_init(Queue *q) {
    q->head = q->tail = NULL;
    q->size = 0;
}

bool queue_enqueue(Queue *q, int value) {
    QueueNode *n = malloc(sizeof *n);
    if (!n) return false;
    n->value = value;
    n->next = NULL;
    if (q->tail) q->tail->next = n;
    else q->head = n;
    q->tail = n;
    q->size++;
    return true;
}

bool queue_dequeue(Queue *q, int *out) {
    if (!q->head) return false;
    QueueNode *n = q->head;
    if (out) *out = n->value;
    q->head = n->next;
    if (!q->head) q->tail = NULL;
    free(n);
    q->size--;
    return true;
}

bool queue_peek(const Queue *q, int *out) {
    if (!q->head) return false;
    *out = q->head->value;
    return true;
}

bool queue_is_empty(const Queue *q) {
    return q->head == NULL;
}

void queue_clear(Queue *q) {
    while (queue_dequeue(q, NULL)) {}
}
