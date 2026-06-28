#include<stdio.h>
#include<unistd.h>
#include<string.h>
typedef struct block{
    size_t size;
    int free;
    struct block* next;
}block;
#define BLOCK_SIZE sizeof(block)
block* freelist=NULL;
block* find_free_block(size_t size){
    block* curr= freelist;
    while(curr){
        if(curr->free && curr->size>=size)return curr;
        curr=curr->next;
    }
    return NULL;
}
block* request_space(size_t size){
    block* blk=sbrk(0);
    void* request=sbrk(size+ BLOCK_SIZE);
    if(request==(void*)-1)return NULL;
    blk->size=size;
    blk->free=0;
    blk->next=NULL;
    if(freelist){
        block* temp=freelist;
        while(temp->next){
            temp=temp->next;
        }
        temp->next=blk;
    }
    return blk;
}
void* my_malloc(size_t size){
    if(size<=0)return NULL;
    block* blk;
    if(!freelist){
        blk=request_space(size);
        if(!blk)return NULL;
        freelist=blk;
    }
    else{
        blk=find_free_block(size);
        if(!blk){
            blk=request_space(size);
            if(!blk)return NULL;
        }
        else {
            blk->free=0;
        }
    }
    return (blk+1);
}
void my_free(void* ptr){
    if(!ptr)return;
    block* blk=(block*)ptr-1;
    blk->free=1;
}
typedef struct qnode{
    int data;
    struct qnode* next;
} qnode;
qnode* front=NULL, *rear=NULL;
void enqueue(int x){
    qnode* newnode=(qnode*)my_malloc(sizeof(qnode));
    newnode->data=x;
    newnode->next=NULL;
    if(!rear){
        front=rear=newnode;
        return;
    }
    rear->next=newnode;
    rear=newnode;
}
int dequeue(){
    if(!front){
        printf("queue underflow\n");
        return -1;
    }
    qnode* temp= front;
    int val=temp->data;
    front=front->next;
    if(!front)rear=NULL;
    my_free(temp);
    return val;
}
void print_queue(){
    qnode* temp=front;
    while(temp){
        printf("%d <- ", temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}
int main(){
    enqueue(4);
    enqueue(5);
    enqueue(6);
    print_queue();
    printf("dequeued %d\n", dequeue());
    enqueue(3);
    printf("dequeued %d\n", dequeue());
    print_queue();
}