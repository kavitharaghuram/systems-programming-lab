#include<stdio.h>
#include "sortutils.h"
int main(){
int arr[]= {4, 3, 2, 1};
bubblesort(arr, 4);
for(int i=0; i<4;i++){
 printf("%d ", arr[i]);
}
printf("\n");
return 0;
}

