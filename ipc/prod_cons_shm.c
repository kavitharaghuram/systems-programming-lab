#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<sys/wait.h>
#include<sys/shm.h>
#include<sys/ipc.h>
#include<unistd.h>
#include<sys/types.h>
int main(int argc, char* argv[]){
    if(argc!=3){
        printf("usage %s n t", argv[0]);
        exit(0);
    }
    int n=atoi(argv[1]);
    int t=atoi(argv[2]);
    int shmid=shmget(IPC_PRIVATE, 2*sizeof(int), IPC_CREAT|0666);
    int* M=(int*)shmat(shmid, NULL, 0);
    M[0]=0;
    printf("Producer is alive\n");
    fflush(stdout);
    srand(time(NULL));
    for(int i=1; i<=n; i++){
        pid_t pid= fork();
        if(pid==0){
            int my_id=i;
            int count=0;
            int sum=0;
            printf("Consumer %d is alive\n", my_id);
            while(1){
                while(M[0]!=i && M[0]!=-1);
                if(M[0]==-1)break;
                int item=M[1];
                count++;
                sum+=item;
#ifdef VERBOSE
    printf("Consumer %d reads %d item\n", my_id, item);
    fflush(stdout);
#endif
                 M[0]=0;
            }
            printf("Consumer %d consumed %d items; check sum %d\n", my_id, count, sum);
            fflush(stdout);

            shmdt(M);
            exit(0);
        }

    }
    int* prod_count=calloc(n+1, sizeof(int));
    int* prod_sum=calloc(n+1, sizeof(int));
    int total=0;
    for(int i=0; i<t; i++){
        int item= rand()%900 + 100;
        int c= rand()%n+1;
        while(M[0]!=0);
        M[0]=c;
#ifdef SLEEP
     usleep(rand()%10+1);
#endif
         M[1]=item;
         prod_count[c]++;
         prod_sum[c]+=item;
         total++;
#ifdef VERBOSE
     printf("Producer produces %d item for %d consumer\n", item, c);
     fflush(stdout);
#endif
    }
    while(M[0]!=0);
    M[0]=-1;
    for(int i=0; i<n; i++)wait(NULL);
    printf("Producer produced total %d\n", total);
    for(int i=1; i<=n; i++){
        printf("producer prod %d items for %d consumer check sum %d\n", prod_count[i], i, prod_sum[i]);
    }
    shmdt(M);
    shmctl(shmid, IPC_RMID, NULL);
    free(prod_count);
    free(prod_sum);
    return 0;
}