#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/*
 * Stack of ints (LIFO: last pushed is first popped).
 * Linked-list based: every operation is O(1), except stack_clear which is O(n).
 *
 * Usage:
 *     Stack s;
 *     stack_init(&s);
 *     stack_push(&s, 5);
 *     int v;
 *     if (stack_pop(&s, &v)) { ... }
 *     stack_clear(&s);      // always call when done, to free memory
 */

typedef struct StackNode {
    int value;
    struct StackNode *next;   /* node below this one, NULL at the bottom */
} StackNode;

typedef struct {
    StackNode *top;   /* NULL when the stack is empty */
    int size;         /* number of elements; read-only for callers */
} Stack;

/*
 * Prepares an empty stack. Must be called before any other function.
 * Do not call on a stack that still holds elements (call stack_clear first),
 * or its nodes leak.
 */
void stack_init(Stack *s);

/*
 * Puts value on top of the stack.
 * Returns true on success, false if memory allocation failed
 * (the stack is left unchanged).
 */
bool stack_push(Stack *s, int value);

/*
 * Removes the top element.
 * If out is not NULL, the removed value is stored in *out.
 * Returns true on success, false if the stack is empty
 * (*out is not touched).
 */
bool stack_pop(Stack *s, int *out);

/*
 * Reads the top element without removing it.
 * The value is stored in *out, which must not be NULL.
 * Returns true on success, false if the stack is empty
 * (*out is not touched).
 */
bool stack_peek(const Stack *s, int *out);

/* Returns true if the stack has no elements. */
bool stack_is_empty(const Stack *s);

/*
 * Removes and frees every element. The stack is empty and
 * still usable afterwards.
 */
void stack_clear(Stack *s);

#endif
