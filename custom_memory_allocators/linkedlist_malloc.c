#include<stdio.h>
#include<unistd.h>
typedef struct block {
    size_t size;
    int free; // 0 for allocated 1 for free
    struct block* next;
} block;
#define BLOCK_SIZE sizeof(block)
block* freelist=NULL;
block* find_free_block(size_t size){
    block* curr= freelist;
    while(curr){
        if(curr->free && curr->size>=size) return curr;
        curr=curr->next;
    }
    return NULL;
}
block* request_space(size_t size){
    block* block_ptr= sbrk(0); //get heap end
    void* request= sbrk(size + BLOCK_SIZE); //expand heap
    if(request==(void*)-1) return NULL;
    block_ptr->size=size;
    block_ptr->free=0;
    block_ptr->next=NULL;
    if(freelist){
        block* temp=freelist;
        while(temp->next){
            temp=temp->next;
        }
        temp->next=block_ptr;
    }
    return block_ptr;
}
void* my_malloc(size_t size){
    if(size<=0)return NULL;
    block* blk;
    if(!freelist){
        blk= request_space(size);
        if(!blk)return NULL;
        freelist=blk;
    }
    else{
        blk= find_free_block(size);
        if(!blk){
            blk=request_space(size);
            if(!blk)return NULL;
        } else {
            blk->free=0;
        }
    }
    return (blk+1);
}
void my_free(void* ptr){
    if(!ptr)return;
    block* blk= (block*)ptr-1;
    blk->free=1;
}
typedef struct node {
    int data;
    struct node* next;
} node;

void insert_at_end(node** head, int val){
    node* newnode=(node*)my_malloc(sizeof(node));
    if(!newnode){
        printf("alloc failed");
        return;
    }
    newnode->data=val;
    newnode->next=NULL;
    if(*head==NULL){
        *head=newnode;
        return;
    }
    node* temp=*head;
    while(temp->next){
        temp=temp->next;
    }
    temp->next= newnode;
}
void delete_at_pos(node** head, int pos){
    if(*head==NULL || pos <0)return;
    node* temp=*head;
    if(pos==0){
        *head=temp->next;
        my_free(temp);
        return;
    }
    for(int i=0; temp && i<pos-1; i++){
        temp=temp->next;
    }
    if(!temp || !temp->next)return;
    node* node_to_del=temp->next;
    temp->next=node_to_del->next;
    my_free(node_to_del);
}
void printlist(node* head){
    node* temp= head;
    while(temp){
        printf("%d", temp->data);
        if(temp->next)printf(" -> ");
        temp=temp->next;
    }
    printf("\n");
}
void free_list(node** head){
    node* temp= *head;
    while(temp){
        node* next= temp->next;
        my_free(temp);
        temp=next;
    }
    *head=NULL;
}
int main(){
    node* head= NULL;
    for(int i=1; i<=10; i++){
        insert_at_end(&head, i);
    }
    printf("initial list: ");
    printlist(head);

    delete_at_pos(&head, 2);
    delete_at_pos(&head, 5);
    printf("after deletion: ");
    printlist(head);

    free_list(&head);
    return 0;
}