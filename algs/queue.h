#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/*
 * Queue of ints (FIFO: first enqueued is first dequeued).
 * Linked-list based with head and tail pointers: every operation is O(1),
 * except queue_clear which is O(n).
 *
 * Usage:
 *     Queue q;
 *     queue_init(&q);
 *     queue_enqueue(&q, 5);
 *     int v;
 *     if (queue_dequeue(&q, &v)) { ... }
 *     queue_clear(&q);      // always call when done, to free memory
 */

typedef struct QueueNode {
    int value;
    struct QueueNode *next;   /* node behind this one, NULL at the tail */
} QueueNode;

typedef struct {
    QueueNode *head;   /* front: next to be dequeued; NULL when empty */
    QueueNode *tail;   /* back: last enqueued; NULL when empty */
    int size;          /* number of elements; read-only for callers */
} Queue;

/*
 * Prepares an empty queue. Must be called before any other function.
 * Do not call on a queue that still holds elements (call queue_clear first),
 * or its nodes leak.
 */
void queue_init(Queue *q);

/*
 * Adds value at the back of the queue.
 * Returns true on success, false if memory allocation failed
 * (the queue is left unchanged).
 */
bool queue_enqueue(Queue *q, int value);

/*
 * Removes the front element.
 * If out is not NULL, the removed value is stored in *out.
 * Returns true on success, false if the queue is empty
 * (*out is not touched).
 */
bool queue_dequeue(Queue *q, int *out);

/*
 * Reads the front element without removing it.
 * The value is stored in *out, which must not be NULL.
 * Returns true on success, false if the queue is empty
 * (*out is not touched).
 */
bool queue_peek(const Queue *q, int *out);

/* Returns true if the queue has no elements. */
bool queue_is_empty(const Queue *q);

/*
 * Removes and frees every element. The queue is empty and
 * still usable afterwards.
 */
void queue_clear(Queue *q);

#endif
