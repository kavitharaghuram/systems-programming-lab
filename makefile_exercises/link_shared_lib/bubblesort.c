#include<stdio.h>
#include "sortutils.h"
void bubblesort(int arr[], int n){
  for(int i=0; i<n; i++){
   for(int j=0; j<n-1-i; j++){
     if (arr[j+1]<arr[j]){
       int temp= arr[j];
       arr[j]=arr[j+1];
       arr[j+1]= temp;
     }
  }
}
}

