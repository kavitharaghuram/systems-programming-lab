#include<stdio.h>
#include<stdlib.h>
#include<semaphore.h>
#include<unistd.h>
#include<pthread.h>
int shared=0;
sem_t mutex;
void* fun1(void* arg){
    sem_wait(&mutex);
    printf("Value before incrementing shared %d\n", shared);
    int local=shared;
    local++;
    sleep(1);
    shared=local;
    printf("value after incrementing shared %d\n", shared);
    sem_post(&mutex);
    return NULL;
}
void* fun2(void* arg){
    sem_wait(&mutex);
    int local=shared;
    printf("Value before decrementing %d\n", shared);
    local--;
    sleep(1);
    shared=local;
    printf("value after decrementing %d\n", shared);
    sem_post(&mutex);
    return NULL;
}
int main(){
    pthread_t th1, th2;
    sem_init(&mutex, 0, 1);
    pthread_create(&th1, NULL, fun1, NULL);
    pthread_create(&th2, NULL, fun2, NULL);

    pthread_join(th1, NULL);
    pthread_join(th2, NULL);
    
    printf("final value of shared %d\n", shared);
    sem_destroy(&mutex);
    return 0;
}