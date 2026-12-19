#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

typedef struct StackNode {
    int value;
    struct StackNode *next;   /* node below this one, NULL at the bottom */
} StackNode;

struct Stack {
    StackNode *top;   /* NULL when the stack is empty */
    int size;
};

static void fatal(const char *msg) {
    fprintf(stderr, "stack error: %s\n", msg);
    exit(1);
}

Stack *CreateStack(void) {
    Stack *S = malloc(sizeof *S);
    if (!S) return NULL;
    S->top = NULL;
    S->size = 0;
    return S;
}

void Push(int x, Stack *S) {
    StackNode *n = malloc(sizeof *n);
    if (!n) fatal("out of memory");
    n->value = x;
    n->next = S->top;
    S->top = n;
    S->size++;
}

int Top(const Stack *S) {
    if (!S->top) fatal("Top on empty stack");
    return S->top->value;
}

int Pop(Stack *S) {
    if (!S->top) fatal("Pop on empty stack");
    StackNode *n = S->top;
    int x = n->value;
    S->top = n->next;
    free(n);
    S->size--;
    return x;
}

bool StackIsEmpty(const Stack *S) {
    return S->top == NULL;
}

int StackSize(const Stack *S) {
    return S->size;
}

void DestroyStack(Stack *S) {
    if (!S) return;
    while (S->top) Pop(S);
    free(S);
}
