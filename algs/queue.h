#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/*
 * Queue - abstract data type of ints, FIFO (First In, First Out):
 * the first element enqueued is the first one dequeued.
 * All operations are O(1) except DestroyQueue, which is O(n).
 *
 * The structure is opaque: use only the functions below.
 *
 * Usage:
 *     Queue *q = CreateQueue();
 *     Enqueue(5, q);
 *     int x = Dequeue(q);
 *     DestroyQueue(q);      // always call when done, to free memory
 *
 * Error handling: Front and Dequeue must not be called on an empty queue.
 * Check QueueIsEmpty first. Calling them on an empty queue prints an error
 * message and terminates the program.
 */

typedef struct Queue Queue;

/*
 * CreateQueue - returns a new empty queue.
 * Returns NULL if memory allocation failed.
 */
Queue *CreateQueue(void);

/*
 * Enqueue - adds x at the end of queue Q.
 * Terminates the program if memory allocation fails.
 */
void Enqueue(int x, Queue *Q);

/*
 * Front - returns the element at the beginning of Q, without changing Q.
 * Precondition: Q is not empty.
 */
int Front(const Queue *Q);

/*
 * Dequeue - removes the element at the beginning of Q and returns it.
 * Precondition: Q is not empty.
 */
int Dequeue(Queue *Q);

/* QueueIsEmpty - returns true if Q has no elements, false otherwise. */
bool QueueIsEmpty(const Queue *Q);

/* QueueSize - returns the number of elements in Q. */
int QueueSize(const Queue *Q);

/*
 * DestroyQueue - frees Q and all its elements.
 * Q must not be used afterwards. Passing NULL is allowed and does nothing.
 */
void DestroyQueue(Queue *Q);

#endif
