#include <stdlib.h>
#include "stack.h"

void stack_init(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

bool stack_push(Stack *s, int value) {
    StackNode *n = malloc(sizeof *n);
    if (!n) return false;
    n->value = value;
    n->next = s->top;
    s->top = n;
    s->size++;
    return true;
}

bool stack_pop(Stack *s, int *out) {
    if (!s->top) return false;
    StackNode *n = s->top;
    if (out) *out = n->value;
    s->top = n->next;
    free(n);
    s->size--;
    return true;
}

bool stack_peek(const Stack *s, int *out) {
    if (!s->top) return false;
    *out = s->top->value;
    return true;
}

bool stack_is_empty(const Stack *s) {
    return s->top == NULL;
}

void stack_clear(Stack *s) {
    while (stack_pop(s, NULL)) {}
}
