#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/* Basic stack of ints (LIFO), linked-list based. */
typedef struct StackNode {
    int value;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

void stack_init(Stack *s);
bool stack_push(Stack *s, int value);        /* false if out of memory */
bool stack_pop(Stack *s, int *out);          /* false if empty */
bool stack_peek(const Stack *s, int *out);   /* false if empty */
bool stack_is_empty(const Stack *s);
void stack_clear(Stack *s);                  /* frees all nodes */

#endif
