#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/*
 * Stack - abstract data type of ints, LIFO (Last In, First Out):
 * the last element pushed is the first one popped.
 * All operations are O(1) except DestroyStack, which is O(n).
 *
 * The structure is opaque: use only the functions below.
 *
 * Usage:
 *     Stack *s = CreateStack();
 *     Push(5, s);
 *     int x = Pop(s);
 *     DestroyStack(s);      // always call when done, to free memory
 *
 * Error handling: Top and Pop must not be called on an empty stack.
 * Check StackIsEmpty first. Calling them on an empty stack prints an error
 * message and terminates the program.
 */

typedef struct Stack Stack;

/*
 * CreateStack - returns a new empty stack.
 * Returns NULL if memory allocation failed.
 */
Stack *CreateStack(void);

/*
 * Push - puts x on top of stack S.
 * Terminates the program if memory allocation fails.
 */
void Push(int x, Stack *S);

/*
 * Top - returns the element on top of S, without changing S.
 * Precondition: S is not empty.
 */
int Top(const Stack *S);

/*
 * Pop - removes the element on top of S and returns it.
 * Precondition: S is not empty.
 */
int Pop(Stack *S);

/* StackIsEmpty - returns true if S has no elements, false otherwise. */
bool StackIsEmpty(const Stack *S);

/* StackSize - returns the number of elements in S. */
int StackSize(const Stack *S);

/*
 * DestroyStack - frees S and all its elements.
 * S must not be used afterwards. Passing NULL is allowed and does nothing.
 */
void DestroyStack(Stack *S);

#endif
