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
void* my_calloc(size_t nums, size_t size){
    size_t total=nums*size;
    void* ptr=my_malloc(total);
    if(!ptr){
        printf("malloc failed");
        return NULL;
    }
    memset(ptr, 0, total);
    return ptr;
}
int** create_matrix(int rows, int cols){
    int** matrix=(int**)my_calloc(rows, sizeof(int*));
    for(int j=0; j<rows; j++){
        matrix[j]=(int*)my_calloc(cols, sizeof(int));
    }
    return matrix;
}
void fill_matrix(int** matrix, int rows, int cols){
    int k=1;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            matrix[i][j]=k++;
        }
        printf("\n");
    }
}
void free_matrix(int** matrix, int rows){
    for(int i=0; i<rows; i++){
        my_free(matrix[i]);
    }
    my_free(matrix);
}
void print_matrix(int** matrix, int rows, int cols){
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}
int main(){
    int rows=3, cols=3;
    int** matrix=create_matrix(rows, cols);
    printf("Matrix initialised with zero values\n");
    print_matrix(matrix, rows, cols);
    fill_matrix(matrix, rows, cols);
    printf("matrix after filling\n");
    print_matrix(matrix, rows, cols);
    free_matrix(matrix, rows);
    printf("Memory freed successfully\n");
}