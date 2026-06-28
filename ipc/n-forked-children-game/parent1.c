#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<signal.h>
int playing_count;
int n;
int* status; //0 playing 1 catch 2 miss 3 out
pid_t* child_pids;
int last_index=-1;
void after_printing(){
    if(status[last_index]==2){
        status[last_index]=3;
    }
    if(playing_count==1){
        for(int i=0; i<n; i++){
            kill(child_pids[i], SIGINT);
        }
        exit(1);
        return;
    }
    int next=(last_index+1)%n;
    while(status[next]==3){
        next=(next+1)%n;
    }
    last_index=next;
    kill(child_pids[next], SIGUSR2);
}
void start_printing_phase(){
    pid_t dummy= fork();
    if(dummy==0){
        execl("./dummy", "dummy", NULL);
        perror("exec failed");
        exit(1);
    }
    FILE* dfp= fopen("dummycpid.txt", "w");
    if(!dfp){
        perror("openinf dummycpid.txt");
        exit(1);
    }
    fprintf(dfp, "%d", dummy);
    fclose(dfp);
    kill(child_pids[0], SIGUSR1);
    waitpid(dummy, NULL, 0);
    printf("\n");
    fflush(stdout);
    after_printing();
}
void handle_catch(int sig){
    status[last_index]=1;
    start_printing_phase();
}
void handle_miss(int sig){
    status[last_index]=2;
    playing_count--;
    start_printing_phase();
}
int main(int argc, char* argv[]){
    n=atoi(argv[1]);
    child_pids=malloc(n*sizeof(pid_t));
    status=malloc(n*sizeof(int));
    for(int i=0; i<n; i++)status[i]=0;
    playing_count=n;
    for(int i=0; i<n; i++){
        pid_t pid= fork();
        if(pid==0){
            char child_no_str[10];
        sprintf(child_no_str, "%d", i+1);
        execl("./child", "child", child_no_str, NULL);
        perror("exec failed");
        exit(1);

        }
        else {
            child_pids[i]=pid;
        }
    }
    FILE* fp= fopen("childpid.txt", "w");
    fprintf(fp, "%d\n", n);
    for(int i=0; i<n; i++){
        fprintf(fp, "%d\n", child_pids[i]);
    }
    fclose(fp);
    signal(SIGUSR2, handle_miss);
    signal(SIGUSR1, handle_catch);
    sleep(2);
    last_index=0;
    kill(child_pids[0], SIGUSR2);
    while(1)pause();
}