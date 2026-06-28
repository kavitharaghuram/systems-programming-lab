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
int my_strlen(const char* str){
    int len=0;
    while(str[len]!='\0')len++;
    return len;
}
char* my_strcpy(char* dest, const char* src){
    int i=0;
    while(src[i]!='\0'){
        dest[i]=src[i];
        i++;
    }
    dest[i]='\0';
    return dest;
}
char* my_strdup(const char* str){
    int len=my_strlen(str);
    char* copy=(char*)my_malloc(len+1);
    if(!copy)return NULL;
    my_strcpy(copy, str);
    return copy;
}
char* my_strcat(char* dest, const char* src){
    int i=0, j=0;
    while(dest[i]!='\0'){
        i++;
    }
    while(src[j]!='\0'){
        dest[i++]=src[j++];
    }
    dest[i]='\0';
    return dest;
}
int my_strcmp(const char* s1, const char* s2){
    int i=0;
    while(s1[i] && s2[i]){
        if(s1[i]!=s2[i]) return s1[i]-s2[i];
        i++;
    }
    return s1[i]-s2[i];
}
int main(){
    char str1[] = "Hello";
    char str2[] = "World";

    printf("Length of str1: %d\n", my_strlen(str1));

    char buffer[100];
    my_strcpy(buffer, str1);
    printf("Copied string: %s\n", buffer);

    my_strcat(buffer, str2);
    printf("Concatenated (in-place): %s\n", buffer);

    char* dup = my_strdup(str1);
    printf("Duplicated string: %s\n", dup);

    int cmp = my_strcmp(str1, str2);
    printf("Comparison result: %d\n", cmp);

    my_free(dup);

    return 0;
}