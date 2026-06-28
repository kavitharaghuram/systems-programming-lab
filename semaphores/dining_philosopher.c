#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>
#define N 5
sem_t forks[N];
void* philosopher(int* num){
    int id=*(int*)num;
    printf("Philosopher %d is thinking\n", id);
    sleep(1);
    if(id==N-1){
        sem_wait(&forks[(id+1)%N]);
        sem_wait(&forks[id]);
    }
    else{
        sem_wait(&forks[id]);
        sem_wait(&forks[(id+1)%N]);
    }
    printf("Philosopher %d started eating\n",id);
    sleep(2);
    sem_post(&forks[id]);
    sem_post(&forks[(id+1)%N]);
    printf("Philosopher %d is done eating\n", id);
    return NULL;
}
int main(){
    pthread_t ph[N];
    for(int i=0; i<N; i++){
        sem_init(&forks[i], 0, 1);
    }
    int id[N];
    for(int i=0; i<N; i++){
        id[i]=i;
        pthread_create(&ph[i], NULL, philosopher, &id[i]);
    }
    for(int i=0; i<N; i++){
        pthread_join(ph[i], NULL);
    }
    for(int i=0; i<N; i++){
        sem_destroy(&forks[i]);
    }
    return 0;
}