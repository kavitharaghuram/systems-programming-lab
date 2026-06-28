#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<stdlib.h>
#include<unistd.h>

sem_t tobaccoAndPaper, paperAndMatches, tobaccoAndMatches, doneSmoking;
void* bartender(void* arg){
while(1){
    int r= rand()%3;
    if(r==0){
        printf("Bartender places tobacco and matches\n");
        sem_post(&tobaccoAndMatches);
    }
    else if(r==1){
        printf("Bartender places tobacco and paper\n");
        sem_post(&tobaccoAndPaper);
    }
    else if(r==2){
        printf("Bartender places paper and matches\n");
        sem_post(&paperAndMatches);
    }
    sem_wait(&doneSmoking);
    sleep(1);
 }
 return NULL;
}

void* smokerwithtobacco(void* arg){
    while(1){
        sem_wait(&paperAndMatches);
        printf("Smoker with tobacco smokes\n");
        sleep(2);
        sem_post(&doneSmoking);
    }
    return NULL;
}

void* smokerwithmatches(void* arg){
    while(1){
        sem_wait(&tobaccoAndPaper);
        printf("SMoker with matches smokes\n");
        sleep(2);
        sem_post(&doneSmoking);
    }
    return NULL;
}

void* smokerwithpaper(void* arg){
    while(1){
        sem_wait(&tobaccoAndMatches);
        printf("SMoker with paper smokes\n");
        sleep(2);
        sem_post(&doneSmoking);
    }
    return NULL;
}

int main(){
    pthread_t smokerA, smokerB, smokerC, agent;
    sem_init(&tobaccoAndPaper, 0, 0);
    sem_init(&tobaccoAndMatches, 0, 0);
    sem_init(&paperAndMatches, 0, 0);
    sem_init(&doneSmoking, 0, 0);

    pthread_create(&smokerA, NULL, smokerwithtobacco, NULL);
    pthread_create(&smokerB, NULL, smokerwithpaper, NULL);
    pthread_create(&smokerC, NULL, smokerwithmatches, NULL);
    pthread_create(&agent, NULL, bartender, NULL);

    pthread_join(agent, NULL);

    sem_destroy(&tobaccoAndMatches);
    sem_destroy(&tobaccoAndPaper);
    sem_destroy(&paperAndMatches);
    sem_destroy(&doneSmoking);

    return 0;
}