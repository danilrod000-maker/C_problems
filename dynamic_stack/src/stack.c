#include <stdlib.h>
#include <stdio.h>
#include "stack.h"

void stack_create(Stack *s){
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

void stack_destroy(Stack *s){
    free(s->data); 
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}
size_t stack_size(Stack *s){
    return s->size;
}

void stack_push(Stack *s, void *elem){
    if (s->size == s->capacity) {
        size_t new_cap = (s->capacity == 0) ? 1 : s->capacity * 2;
        void **new_data = realloc(s->data, new_cap * sizeof(void *));
        if (new_data == NULL) {
            printf("no memory");
            return;
        }
        s->data = new_data;
        s->capacity = new_cap;
    }
    s->data[s->size] = elem;
    s->size++;
}

Pointer stack_peek(Stack *s){
    return (s->size != 0) ? s->data[s->size - 1] : NULL;
}

Pointer stack_pop(Stack *s){
    if (s->size == 0) {
        return NULL;
    }
    Pointer elem = stack_peek(s); 
    s->data[--s->size] = NULL;
    if (s->size == 0) {
       stack_destroy(s);
    } else if (s->size <= s->capacity / 4) {
        size_t new_cap = s->capacity / 2;
        void **new_data = realloc(s->data, new_cap * sizeof(void *));
        if (new_data != NULL) {
            s->data = new_data;
            s->capacity = new_cap;
        }
    }
    return elem;
}