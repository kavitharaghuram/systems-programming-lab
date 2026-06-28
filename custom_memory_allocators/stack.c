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
    block* curr=freelist;
    while(curr){
        if(curr->free && curr->size>=size)return curr;
        curr=curr->next;
    }
    return NULL;
}
block* request_space(size_t size){
    block* blk= sbrk(0);
    void* request= sbrk(size+ BLOCK_SIZE);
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
    if(size<=0)return 0;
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
typedef struct node {
    int data;
    struct node* next;
} node;
node* top=NULL;
void push(int x){
    node* newnode=(node*)my_malloc(sizeof(node));
    newnode->data=x;
    newnode->next=top;
    top=newnode;
}
int pop(){
    if(!top){
        printf("stack underflow");
        return -1;
    }
    node* temp=top;
    int val=temp->data;
    top=top->next;
    my_free(temp);
    return val;
}
int peek(){
    if(!top)return -1;
    return top->data;
}
void print_stack(){
    node* temp=top;
    while(temp){
        printf("%d", temp->data);
        if(temp->next)printf(" -> ");
        temp=temp->next;
    }
    printf("\n");
}
int main(){
    push(1);
    push(2);
    push(3);
    print_stack();
    printf("popped %d\n", pop(2));
    print_stack();
    peek();

}