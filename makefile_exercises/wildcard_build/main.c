#include<stdio.h>
#include "math.h"
#include "util.h"
int main(){
  int a, b;
  printf("Enter a, b: ");
  scanf("%d %d", &a, &b);
 int  res= sum(a, b);
  print_res(res);
  res= prod(a, b);
  print_res(res);
}

