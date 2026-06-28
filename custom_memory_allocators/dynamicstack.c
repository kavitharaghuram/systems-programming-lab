#include <stdio.h>
#include <string.h>

typedef struct {
    int* data;
    int top;
    int capacity;
} Stack;

void* my_realloc(void* ptr, size_t size){
    if(!ptr) return my_malloc(size);

    block* blk = (block*)ptr - 1;
    if(blk->size >= size) return ptr;

    void* newptr = my_malloc(size);
    memcpy(newptr, ptr, blk->size);
    my_free(ptr);
    return newptr;
}

void init_stack(Stack* s, int cap){
    s->data = (int*)my_malloc(cap * sizeof(int));
    s->top = -1;
    s->capacity = cap;
}

void push(Stack* s, int val){
    if(s->top == s->capacity - 1){
        s->capacity *= 2;
        s->data = (int*)my_realloc(s->data, s->capacity * sizeof(int));
    }
    s->data[++s->top] = val;
}

int pop(Stack* s){
    if(s->top == -1){
        printf("Stack underflow\n");
        return -1;
    }
    return s->data[s->top--];
}

void print_stack(Stack* s){
    for(int i = 0; i <= s->top; i++){
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

void free_stack(Stack* s){
    my_free(s->data);
}