#include <stdio.h>

typedef struct {
    int* arr;
    int front, rear;
    int size;
    int capacity;
} CQueue;

void init_queue(CQueue* q, int cap){
    q->arr = (int*)my_malloc(cap * sizeof(int));
    q->front = 0;
    q->size = 0;
    q->capacity = cap;
    q->rear = cap - 1;
}

void resize_queue(CQueue* q){
    int newcap = q->capacity * 2;
    int* newarr = (int*)my_malloc(newcap * sizeof(int));

    for(int i = 0; i < q->size; i++){
        newarr[i] = q->arr[(q->front + i) % q->capacity];
    }

    my_free(q->arr);
    q->arr = newarr;
    q->front = 0;
    q->rear = q->size - 1;
    q->capacity = newcap;
}

void enqueue(CQueue* q, int val){
    if(q->size == q->capacity){
        resize_queue(q);
    }

    q->rear = (q->rear + 1) % q->capacity;
    q->arr[q->rear] = val;
    q->size++;
}

int dequeue(CQueue* q){
    if(q->size == 0){
        printf("Queue empty\n");
        return -1;
    }

    int val = q->arr[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    return val;
}

void print_queue(CQueue* q){
    for(int i = 0; i < q->size; i++){
        printf("%d ", q->arr[(q->front + i) % q->capacity]);
    }
    printf("\n");
}

void free_queue(CQueue* q){
    my_free(q->arr);
}