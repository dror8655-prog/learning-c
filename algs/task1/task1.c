/* Task 1: practice with stacks and queues.
 * Build (from algs/):  gcc -Wall -o task1/task1 task1/task1.c stack.c queue.c -I.
 */
#include <stdio.h>
#include "stack.h"
#include "queue.h"

int main(void) {
    Stack *S = CreateStack();
    Queue *Q = CreateQueue();

    for (int i = 1; i <= 3; i++) {
        Push(i, S);
        Enqueue(i, Q);
    }

    printf("stack size %d, top %d\n", StackSize(S), Top(S));
    printf("queue size %d, front %d\n", QueueSize(Q), Front(Q));

    printf("stack pops: ");
    while (!StackIsEmpty(S)) printf("%d ", Pop(S));
    printf("\nqueue dequeues: ");
    while (!QueueIsEmpty(Q)) printf("%d ", Dequeue(Q));
    printf("\n");

    /* TODO: write the task here */

    DestroyStack(S);
    DestroyQueue(Q);
    return 0;
}
