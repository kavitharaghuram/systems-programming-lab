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

int* create_matrix(int rows, int cols){
    return (int*)my_malloc(rows* cols * sizeof(int)); 
}
void set_val(int* mat, int cols, int i, int j, int val){
    mat[i*cols + j]=val;
}
int get_value(int* mat, int cols, int i, int j){
    return mat[i* cols + j];
}
void print_matrix(int* mat, int rows, int cols){
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ", mat[i*cols + j]);
        }
        printf("\n");
    }
}
int main(){
    int rows = 3, cols = 3;

    // create matrix
    int* mat = create_matrix(rows, cols);

    if(!mat){
        printf("Memory allocation failed\n");
        return 1;
    }

    // fill matrix
    int val = 1;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            set_val(mat, cols, i, j, val++);
        }
    }

    printf("Matrix:\n");
    print_matrix(mat, rows, cols);

    // access a specific element
    printf("Element at (1,2): %d\n", get_value(mat, cols, 1, 2));

    // free memory
    my_free(mat);

    printf("Memory freed successfully\n");

    return 0;
}