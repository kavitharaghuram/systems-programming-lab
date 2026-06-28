#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>
#define BUFFER_SIZE 5
sem_t full, empty, mutex;
int count=0;
int buffer[BUFFER_SIZE];
void* prod(void* arg){
    for(int i=0; i<BUFFER_SIZE; i++){
        sem_wait(&empty);
        sem_wait(&mutex);
        buffer[count]=i;
        count++;
        printf("producer added %d item, count is %d\n", i, count);
        sem_post(&mutex);
        sem_post(&full);
    }
  return NULL;
}
void* cons(void* arg){
    for(int i=0; i<BUFFER_SIZE; i++){
        sem_wait(&full);
        sem_wait(&mutex);
        int item= buffer[count-1];
        count--;
        printf("consumer consumed %d item, count is %d\n", item, count);
        sem_post(&mutex);
        sem_post(&empty);
    }
  return NULL;
}
int main(){
    pthread_t producer, consumer;
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, 5);
    sem_init(&mutex, 0, 1);

    pthread_create(&producer, NULL, prod, NULL);
    pthread_create(&consumer, NULL, cons, NULL);

    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    sem_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&empty);
    return 0;
}