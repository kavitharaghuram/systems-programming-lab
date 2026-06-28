#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<time.h>
pid_t* child_pids;
pid_t dummy_pid;
int res=0; 
int isout=0;
int n;
int child_no;
void handle_sigusr2(int sig){
    if(isout)return;
    int r= rand()%10;
    if(r<8){
        res=1;
        kill(getppid(), SIGUSR1);
    }
    else{
        res=2;
        kill(getppid(), SIGUSR2);
    }
}
void handle_sigusr1(int sig){
    if(isout){
        printf("    ");
    }
    else if(res==0){
        printf("....");
    }
    else if(res==1){
        printf("CATCH  ");
    }
    else if(res==2){
        printf("MISS ");
        isout=1;
    }
    fflush(stdout);
    res=0;
    if(child_no<n){
        kill(child_pids[child_no], SIGUSR1);
    }
    else {
        FILE* dfp= fopen("dummycpid.txt", "r");
        if(!dfp){
            perror("error opening dummycpid,txt");
            exit(1);
        }
        fscanf(dfp, "%d", &dummy_pid);
        fclose(dfp);
        kill(dummy_pid, SIGINT);
    }

}
void handle_sigint(int sig){
    if(!isout){
        printf("Child %d: I am the winner\n", child_no);
    }
    exit(0);
}
int main(int argc, char* argv[]){
    child_no=atoi(argv[1]);
    srand(getpid());
    sleep(1);
    FILE* fp=fopen("childpid.txt", "r");
    fscanf(fp, "%d", &n);
    child_pids=malloc(n*sizeof(pid_t));
    for(int i=0; i<n; i++){
        fscanf(fp, "%d", &child_pids[i]);
    }
    fclose(fp);
    signal(SIGUSR1, handle_sigusr1);
    signal(SIGUSR2, handle_sigusr2);
    signal(SIGINT, handle_sigint);
    while(1)pause();
    return 0;

}