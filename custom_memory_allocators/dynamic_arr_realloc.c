#include<stdio.h>
#include<string.h>
#include<unistd.h>

typedef struct block{
    size_t size;
    int free;
    struct block* next;
} block;
#define BLOCK_SIZE sizeof(block)
block* freelist=NULL;
block* find_free_block(size_t size){
    block* curr= freelist;
    while(curr){
        if(curr->free && curr->size>= size)return curr;
        curr=curr->next;
    }
    return NULL;
}
block* request_space(size_t size){
    block* block_ptr= sbrk(0);
    void* request= sbrk(size+ BLOCK_SIZE);
    if(request==(void*)-1)return NULL;
    block_ptr->size=size;
    block_ptr->free=0;
    block_ptr->next=NULL;
    if(freelist){
        block* temp= freelist;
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
        blk=request_space(size);
        if(!blk)return NULL;
        freelist=blk;
    }
    else{
        blk= find_free_block(size);
        if(!blk){
            blk=request_space(size);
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

void* my_realloc(void* ptr, size_t new_size){
    if(!ptr){
        return my_malloc(new_size);
    }
    if(new_size==0){
        my_free(ptr);
        return NULL;
    }
    block* blk=(block*)ptr-1;
    if(blk->size>=new_size)return ptr;
    void* new_ptr=my_malloc(new_size);
    if(!new_ptr)return NULL;
    memcpy(new_ptr, ptr, blk->size);
    my_free(ptr);
    return new_ptr;
}
typedef struct{
    int* data;
    int size;
    int capacity;
} dynamicArr;

void init_arr(dynamicArr *arr, int initial_size){
    arr->data=(int*)my_malloc(initial_size*sizeof(int));
    arr->size=0;
    arr->capacity=initial_size;
    printf("initial arr created with capacity %d\n", initial_size);
}
void resize_arr(dynamicArr* arr, int new_size){
    arr->data=(int*)my_realloc(arr->data, new_size);
    arr->capacity=new_size;
    printf("Resizing array to new capacity %d\n", new_size);
}
void insert_element(dynamicArr* arr, int value){
    if(arr->size==arr->capacity){
        resize_arr(arr, arr->capacity*2);
    }
    arr->data[arr->size++]=value;
    printf("Inserted %d\n", value);
}
void remove_element(dynamicArr* arr, int index){
    if(index<0 && index>= arr->size)return;
    printf("removing element at index %d\n", index);
    for(int i=index; i<arr->size-1; i++){
        arr->data[i]=arr->data[i+1]; //left shift
    }
    arr->size--;
    if(arr->size < arr->capacity/4){
        resize_arr(arr, arr->capacity/2);
    }
}
void print_arr(dynamicArr* arr){
    printf("Array contents: [");
    for(int i=0; i<arr->size; i++){
        printf("%d", arr->data[i]);
        if(i!=arr->size-1)printf(", ");
    }
    printf("]\n");
}
void free_array(dynamicArr* arr){
    my_free(arr->data);
    arr->data=NULL;
    arr->size=0;
    arr->capacity=0;
    printf("memory freed successfully\n");
}
int main(){
    dynamicArr arr;
    init_arr(&arr, 5);
    insert_element(&arr, 10);
    insert_element(&arr, 20);
    insert_element(&arr, 30);
    print_arr(&arr);
    remove_element(&arr, 1);
    print_arr(&arr);
    resize_arr(&arr, 10);
    print_arr(&arr);
    free_array(&arr);
    return 0;
}