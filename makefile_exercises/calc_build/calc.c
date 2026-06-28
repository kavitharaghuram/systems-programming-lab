#include<stdio.h>
#include "calc.h"

int calc(int a, int b){
  return a*b;
}

int main(){
int a, b;
 printf("enter a and b: ");
 scanf("%d %d", &a, &b);
 printf("result is %d\n", calc(a, b));
}
