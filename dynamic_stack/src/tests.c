#include <assert.h>
#include "stack.h"

void test_create_empty(void) {
    Stack s;
    stack_create(&s);
    assert(stack_size(&s) == 0);
    assert(stack_peek(&s) == NULL);
    assert(stack_pop(&s) == NULL);
    assert(stack_size(&s) == 0);
    stack_destroy(&s);
}
void test_push_peek(void) {
    Stack s;
    stack_create(&s);
    int a = 10, b = 20, c = 30;
    stack_push(&s, &a);
    assert(stack_size(&s) == 1);
    assert(stack_peek(&s) == &a);
    assert(stack_size(&s) == 1);
    stack_push(&s, &b);
    stack_push(&s, &c);
    assert(stack_size(&s) == 3);
    assert(stack_peek(&s) == &c);
    assert(stack_size(&s) == 3);
    stack_destroy(&s);
}
void test_lifo(void) {
    Stack s;
    stack_create(&s);
    int a = 10, b = 20, c = 30;
    stack_push(&s, &a);
    stack_push(&s, &b);
    stack_push(&s, &c);
    assert(stack_pop(&s) == &c);
    assert(stack_size(&s) == 2);
    assert(stack_pop(&s) == &b);
    assert(stack_size(&s) == 1);
    assert(stack_pop(&s) == &a);
    assert(stack_size(&s) == 0);
    assert(stack_pop(&s) == NULL);
    assert(stack_peek(&s) == NULL);
    stack_destroy(&s);
}
void test_realloc(void) {
    Stack s;
    stack_create(&s);
    int arr[100];
    for (int i = 0; i < 100; i++) {
        arr[i] = i;
        stack_push(&s, &arr[i]);
    }
    assert(stack_size(&s) == 100);
    for (int i = 99; i >= 0; i--) {
        Pointer p = stack_pop(&s);
        assert(p == &arr[i]);
        assert(*(int *)p == i);
    }
    assert(stack_size(&s) == 0);
    stack_destroy(&s);
}
void test_interleaved(void) {
    Stack s;
    stack_create(&s);
    int a = 10, b = 20, c = 30;
    stack_push(&s, &a);
    stack_push(&s, &b);
    assert(stack_pop(&s) == &b);
    stack_push(&s, &c);
    assert(stack_peek(&s) == &c);
    assert(stack_pop(&s) == &c);
    assert(stack_pop(&s) == &a);
    assert(stack_pop(&s) == NULL);
    stack_destroy(&s);
}
void test_destroy(void) {
    Stack s;
    stack_create(&s);
    int a = 10, b = 20;
    stack_push(&s, &a);
    stack_push(&s, &b);
    stack_destroy(&s);
    assert(stack_size(&s) == 0);
    assert(stack_peek(&s) == NULL);
    stack_destroy(&s);
}
void test_destroy_empty(void) {
    Stack s;
    stack_create(&s);
    stack_destroy(&s);
    assert(stack_size(&s) == 0);
}