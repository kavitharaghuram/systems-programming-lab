#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    float marks;
} Student;

void* my_calloc(size_t n, size_t size){
    size_t total = n * size;
    void* ptr = my_malloc(total);
    if(!ptr) return NULL;
    memset(ptr, 0, total);
    return ptr;
}

int main(){
    int n = 3;
    Student* arr = (Student*)my_calloc(n, sizeof(Student));

    for(int i = 0; i < n; i++){
        printf("Student %d -> id: %d, marks: %.2f\n",
               i, arr[i].id, arr[i].marks);
    }

    my_free(arr);
    return 0;
}