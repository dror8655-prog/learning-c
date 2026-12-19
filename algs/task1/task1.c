/* Task 1: practice with stacks and queues.
 * Build (from algs/):  gcc -Wall -o task1/task1 task1/task1.c stack.c queue.c -I.
 */
#include <stdio.h>
#include "stack.h"
#include "queue.h"

int main(void) {
    Stack s;
    Queue q;
    int v;

    stack_init(&s);
    queue_init(&q);

    for (int i = 1; i <= 3; i++) {
        stack_push(&s, i);
        queue_enqueue(&q, i);
    }

    printf("stack pops: ");
    while (stack_pop(&s, &v)) printf("%d ", v);
    printf("\nqueue dequeues: ");
    while (queue_dequeue(&q, &v)) printf("%d ", v);
    printf("\n");

    /* TODO: write the task here */
    return 0;
}
