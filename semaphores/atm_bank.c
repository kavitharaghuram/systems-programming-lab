#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>

int shared=1000;
pthread_mutex_t lock;

void* withdraw(void* arg){
    int amount=*(int*)arg;
    pthread_mutex_lock(&lock);
    printf("balance before withdrawal: %d\n", shared);
    printf("withdrawal request: %d\n",amount);
    if(amount>shared){
        printf("insufficient bank balance\n");
    }
    else shared-=amount;
    printf("amount after withdrawal: %d\n", shared);
    pthread_mutex_unlock(&lock);
}
void* deposit(void* arg){
    int amt=*(int*)arg;
    pthread_mutex_lock(&lock);
    printf("balamce before deposit of %d= %d\n", amt, shared);
    shared+=amt;
    printf("amoutn after deposit %d\n", shared);
    pthread_mutex_unlock(&lock);
}
int main(){
    pthread_t atm1, atm2, atm3;
    int w1=400, w2=900, d1=400;
    pthread_mutex_init(&lock, NULL);
    pthread_create(&atm1, NULL, withdraw, &w1);
    pthread_create(&atm2, NULL, deposit, &d1);
    pthread_create(&atm3, NULL, withdraw, &w2);

    pthread_join(atm1, NULL);
    pthread_join(atm2, NULL);
    pthread_join(atm3, NULL);

    pthread_mutex_destroy(&lock);
    printf("Final balance: %d\n", shared);
    return 0;
}